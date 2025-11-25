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

extern "C" TESTAPP_API void PLL2_tests() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
	double freq;
    double lock_time;
    float RFLO_power = -10 dBm;
    float TCXO_power = -10 dBm;
    double lock_detect_voltage;

// Minimal Set UP

   	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);

// 5.4.12 PLL2 N Counter Test    

    // N=8500/RFLO = 1700Mhz, LOCK_DET=100Khz
 	vi->SetCBits("CBIT11",VI_RELAY_CLOSE);
	rf16->Source("RF_LO",RFLO_power ,1700 MHz);
    
    Set_registers("pll2_n8500");
 	tester->WaitmSec(20);

    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,100 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
   
    tester->DLog("PLL2 Nval=8500",freq);

    // N=253643.75/RFLO = 1700Mhz, LOCK_DET=3.351Khz

    Set_registers("pll2_n253643");      
  	tester->WaituSec(500);

    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,3.5 KHz);    
 	tester->WaitmSec(8);
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
    tester->DLog("PLL2 Nval=8500",freq);

    // N=8000/RFLO = 3400Mhz, LOCK_DET=100Khz
	rf16->Source("RF_LO",RFLO_power ,3400 MHz);

    Set_registers("pll2_n8000");      
  	tester->WaitmSec(20);
 
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,106 KHz);    
 	tester->WaitmSec(25);
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
    tester->DLog("PLL2 Nval=8000",freq);
    
// 5.4.16 PLL2 R Counter Test    

    // R=80/TCXO=19.2MHz, LOCK_DET=120KHz
  	rf16->Source("RF_LO",-100 dBm ,1320 MHz);

    Set_registers("pll2_r0x50");      
  	tester->WaituSec(500);
 
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,120 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);

    tester->DLog("PLL2 Rval 0x50",freq);

    // R=4015/TCXO=19.2MHz, LOCK_DET=2391.0Hz  

    Set_registers("pll2_r0xfaf");      
  	tester->WaituSec(500);
 
    ddp->TMUFrequency(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,5 ms,DDP_TMU_COMP_HIGH,2.4 KHz);    
	ddp->TMUArm();
    ddp->TMUMeasure(&freq,10 ms);
    tester->DLog("PLL2 Rval 0xFAF",freq);

// 5.4.21 PLL2 LOCK Detect Counter Test
	vi->SetCBits("CBIT11",VI_RELAY_OPEN);
    ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_HIGH);
	ddp->SetRef("LOCK_DET",DDP_VOL,vdd/2.0);
 	ddp->SetRef("LOCK_DET",DDP_VOH,vdd/2.0);
  	rf16->Source("TCXO",TCXO_power ,19.2 MHz);
 	rf16->Source("RF_LO",-100 dBm ,1 MHz);

    Set_registers("pll2_setlk1"); 

	ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	tester->WaitmSec(5);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DUT_CONNECT,DDP_RELAY_OPEN);

    tester->DLog("LOCK MODE Voltage",lock_detect_voltage);
	
	ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,500 us);    
 	tester->WaitmSec(7);
	ddp->TMUArm();
    Set_registers("pll2_lktime1");
    ddp->TMUMeasure(&lock_time,10 ms);
    tester->DLog("PLL2 Lock Time 1",lock_time);
    
    Set_registers("pll2_setlk2");

   	ddp->TMUPulse(DDP_TMU_PROG_ARM,"LOCK_DET",DDP_TMU_RISING,DDP_TMU_RISING,DDP_TMU_COMP_HIGH,DDP_TMU_COMP_HIGH,0.0,2 ms);    
	ddp->TMUArm();
    Set_registers("pll2_lktime1");
    ddp->TMUMeasure(&lock_time,10 ms);
    tester->DLog("PLL2 Lock Time 2",lock_time);

// 4.5.10 PLL 2 Window Signal   

// 4.5.1 Minimal Set UP

    rf16->Source("TCXO",TCXO_power ,19.2 MHz);

    Set_registers("pll2_setlk3");  

	ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    tester->DLog("LOCK_DET Locked1",lock_detect_voltage);
    
    rf16->Source("TCXO", -50 dBm ,19.2 MHz);
	tester->WaitmSec(5);
    
  	ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    tester->DLog("LOCK_DET Unlocked",lock_detect_voltage);
   
    rf16->Source("TCXO", TCXO_power ,19.2 MHz);
	tester->WaitmSec(20);
  	ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_40MA,2 mA);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    tester->DLog("LOCK_DET Locked2 Voltage",lock_detect_voltage);
    
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
 
}

