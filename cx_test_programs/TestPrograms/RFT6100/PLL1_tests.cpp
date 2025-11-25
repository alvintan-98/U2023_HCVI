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

extern "C" TESTAPP_API void PLL1_tests() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.


	double freq;
    double lock_time;
    double lock_detect_voltage;
    float RFLO_power = -20 dBm;
    float TCXO_power = -10 dBm;
    
// Basic Set UP
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
	rf16->Source("TCXO",RFLO_power ,1320 MHz);
	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);
    
// 5.4.11 PLL1 N Counter Test    

    // N=6600/RFLO = 1320Mhz, LOCK_DET=100Khz
	ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_LOW);
	vi->SetCBits("CBIT11",VI_RELAY_CLOSE);
    
    Set_registers("pll1_n6600");
	tester->WaitmSec(20);

    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,10 ms,DDP_TMU_COMP_HIGH,100 KHz);    
 	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);

  	tester->DLog("PLL1 Nval=6600",freq);
     
    // N=8100/RFLO = 1620Mhz, LOCK_DET=100Khz
 	rf16->Source("RF_LO",RFLO_power ,1620 MHz);

    Set_registers("pll1_n8100");      
 	tester->WaitmSec(5);
 
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,100 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);

 	tester->DLog("PLL1 Nval=8100",freq);

    // N=254043.75/RFLO = 1620Mhz, LOCK_DET=3.1884Khz
  
    Set_registers("pll1_n254043");
  	tester->WaituSec(500);
 
	ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,100 KHz);    
 	tester->WaitmSec(10);
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
  
  	tester->DLog("PLL1 Nval=254043.75",freq);
  
// 5.4.14 PLL1 R Counter Test    

    // R=96/TCXO=19.2MHz, LOCK_DET=100KHz
 	rf16->Source("RF_LO",-50 dBm ,1500 MHz);
    Set_registers("pll1_r0x60");
 	tester->WaituSec(500);

	ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,120 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
   	tester->DLog("PLL1 Nval=254043.75",freq);

     // R=3999/TCXO=19.2MHz, LOCK_DET=2400.6KHz
    Set_registers("pll1_r0xf9f");
 	tester->WaituSec(500);
    
 	ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,2.4 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
  	tester->DLog("PLL1 Rval=0xF9F",freq);
 
// 5.4.18 PLL1 SSB Mixer Divider (3,4,6,8)

// Minimal Set UP

  	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
 	rf16->Source("RF_LO",RFLO_power ,1500 MHz);
 
    // Divide by 3
    Set_registers("pll1_div3");   
 	tester->WaitmSec(20);
    
   	ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,125 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
  	tester->DLog("PLL1 R SSB Div3",freq);
    
    // Divide by 4
    Set_registers("pll1_div4");   
 	tester->WaituSec(500);
    
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,117 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
	tester->DLog("PLL1 R SSB Div4",freq);
    
    // Divide by 6
    Set_registers("pll1_div6");   
 	tester->WaituSec(500);
    
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,109 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
	tester->DLog("PLL1 R SSB Div6",freq);

    // Divide by 8
    Set_registers("pll1_div8"); 
 	tester->WaituSec(500);

    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,105 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
	tester->DLog("PLL1 R SSB Div8",freq);
    
    
// 5.4.19 PLL1 LOCK Detect Counter Test

  	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);

    rf16->Source("TCXO",TCXO_power ,19.2 MHz);
 	rf16->Source("RF_LO",-100 dBm ,1 MHz);
    Set_registers("pll1_setlk1");
    
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	tester->WaitmSec(2);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);

	tester->DLog("LOCK MODE Voltage",lock_detect_voltage);
    
    ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,500 us);    
	ddp->TMUArm();
    Set_registers("pll1_lktime1");
    ddp->TMUMeasure(&lock_time,10 ms);
	tester->DLog("PLL1 Lock Time 1",lock_time);

    Set_registers("pll1_setlk2");    

    ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,2 ms);    
	ddp->TMUArm();
    Set_registers("pll1_lktime2");
    ddp->TMUMeasure(&lock_time,10 ms);
	tester->DLog("PLL1 Lock Time 2",lock_time);

 // 5.4.20 PLL 1 Window Signal   

// Minimal Set UP
    rf16->Source("TCXO",TCXO_power ,19.2 MHz);

    Set_registers("pll1_setlk3");

    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	tester->WaitmSec(5);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
	tester->DLog("LOCK_DET Locked1",lock_detect_voltage);
    
    rf16->Source("TCXO", -50 dBm ,19.2 MHz);
    
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	tester->WaitmSec(5);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);

	tester->DLog("LOCK MODE Voltage Not Locked",lock_detect_voltage);
    
    rf16->Source("TCXO", TCXO_power ,19.2 MHz);
 	tester->WaitmSec(20);
   
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	tester->WaitmSec(5);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
	tester->DLog("LOCK_DET Locked2 Voltage",lock_detect_voltage);
 
	vi->SetCBits("CBIT11",VI_RELAY_OPEN);
  	ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_HIGH);


}

