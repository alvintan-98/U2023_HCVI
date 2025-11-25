// -------------------------------------------------------------------------
// TestScape test function file.
// -----------------------------------------------------------------------//

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Supply_Current_Test() 
{   // 
//{ TestScape Parameters Auto Generated
		double vdd = GetParmFloat ("VDD");

//} TestScape Parameters

// Start writing your test function here.
	int i;
    float TCXO_power = -10 dBm;
    double lock_detect_voltage;    
    double vddmsm_current;
    short num_of_ave = 50;
      
    double supply_results[5];
    float total_current;
//4.2.4 Basic Setup

   ddp->SetUserPinControl("TX_ON",DDP_DRIVER_ON);
   ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
    
//Sleep Current
 	ddp->SetPatternPinControl("SBI_PINS",DDP_DRIVER_ON);
 	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);
    
	Set_registers("sleep_cur"); 

    vi->SetCBits("SLEEP_CBITS",VI_RELAY_CLOSE);
    ddp->SetUserPinControl("TEST",DDP_DRIVER_ON);
    ddp->SetUserPinControl("TEST",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_CLOCK",DDP_DRIVER_ON);
	ddp->SetUserPinControl("SBI_CLOCK",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_DATA",DDP_DRIVER_ON);
	ddp->SetUserPinControl("SBI_DATA",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_STRB",DDP_DRIVER_ON);
	ddp->SetUserPinControl("SBI_STRB",DDP_DATA_HIGH);
	ddp->SetUserPinControl("TX_ON",DDP_DRIVER_ON);
	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
	ddp->SetUserPinControl("LOCK_DET",DDP_DRIVER_OFF);
	ddp->SetUserPinControl("LOCK_DET",DDP_DATA_HIGH);

	vi->Disconnect("VCNTL");
	rf16->ConnectSource(RF16_SOURCE_OFF,"TCXO");
//	rf16->DisconnectMeasure("TCXO"):
	rf16->ConnectSource(RF16_SOURCE_OFF,"RF_LO");
//	rf16->DisconnectMeasure("RF_LO"):
	vi->Disconnect("TX_CP");
	vi->Disconnect("TX_CP_HOLD");
	vi->Disconnect("TX_FAQ");
	vi->Disconnect("RX_CP");
	vi->Disconnect("RX_CP_HOLD");
	vi->Disconnect("RX_FAQ");

	vi->SetVoltage("I_REF",vdd,20 mA, -20 mA);
	vi->Disconnect("IQ_OVI_PINS");

	vi->SetVoltage("ALL_SUPPLIES",vdd,500 uA, -500 uA);
	
    tester->WaitmSec(10);
	ViMeasureAverageCurrent("ALL_SUPPLIES", num_of_ave, 5.05e-6, supply_results);

	total_current = 0;

    for (i = 0 ; i < 5 ; i++)
	{
	   total_current += supply_results[i];
	}
	
  	PinGroupDLog("Sleep Supply Current Pin","ALL_SUPPLIES", supply_results);
	tester->DLog("Sleep Sum",total_current);
     
    
//4.2.5 Idle Currents
	ddp->SetUserPinControl("LOCK_DET",DDP_DRIVER_OFF);
	rf16->Source("TCXO",TCXO_power ,19.2 MHz);

	vi->SetVoltage("ALL_SUPPLIES",vdd,500 uA, -500 uA);
	vi->SetVoltage("VDD_RX_PLL",vdd,20 mA, -20 mA);
  
//Setup RX Dut Board VCO
  	vi->SetVoltage("VCO_DB_VDD",3 V,200 mA, -200 mA);

    ddp->SetRef("VCO_DB_Enable",DDP_VIL,0.0);
	ddp->SetRef("VCO_DB_Enable",DDP_VIH,3.0);
	ddp->SetUserPinControl("VCO_DB_Enable",DDP_DRIVER_ON);
	ddp->SetUserPinControl("VCO_DB_Enable",DDP_DATA_HIGH);

    vi->SetCBits("RF_LOOP_CBITS",VI_RELAY_OPEN);
    

	ddp->SetPatternPinControl("SBI_PINS",DDP_DRIVER_ON);
 	ddp->SetPatternPinControl("SBI_PINS",DDP_DATA_HIGH);

    Set_registers("idle_cur"); 
    Write_register(0x08, 0x40);
    
	ddp->SetUserPinControl("TEST",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_CLOCK",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_DATA",DDP_DATA_LOW);
	ddp->SetUserPinControl("SBI_STRB",DDP_DATA_HIGH);
	ddp->SetUserPinControl("TX_ON",DDP_DATA_LOW);
    tester->WaitmSec(20);
    
    ddp->PinRelay("LOCK_DET",DDP_DRIVER_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
    ddp->PinRelay("LOCK_DET",DDP_BUS_CONNECT,DDP_RELAY_CLOSE);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("LOCK_DET",DDP_I_RANGE_1MA,0 mA);
    tester->WaitmSec(2);
	ddp->PMUMeasure("LOCK_DET",&lock_detect_voltage);
    ddp->PinRelay("LOCK_DET",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_BUS_CONNECT,DDP_RELAY_OPEN);
    ddp->PinRelay("LOCK_DET",DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
  	tester->DLog("LOCK_DET Locked1",lock_detect_voltage);
 
     
    tester->WaitmSec(10);
	total_current = 0;
	ViMeasureAverageCurrent("ALL_SUPPLIES",num_of_ave,5.05e-6,supply_results);
	for (i = 0 ; i < 5 ; i++)
	{
	   total_current += supply_results[i];
	}
  	PinGroupDLogDiffLimits("Idle Supply Current Pin","ALL_SUPPLIES", supply_results);
	tester->DLog("Idle Sum",total_current);
 


//4.2.6 Puncture Currents

    Set_registers("punc_cur");
   	ddp->SetPatternPinControl("SBI_PINS",DDP_DRIVER_ON);
    tester->WaitmSec(10);
	ViMeasureAverageCurrent("ALL_SUPPLIES",num_of_ave,5.05e-6,supply_results);
   	total_current = 0;
	for (i = 0 ; i < 5 ; i++)
	{
	   total_current += supply_results[i];
	}
  	PinGroupDLogDiffLimits("Puncture Supply Current Pin","ALL_SUPPLIES", supply_results);
	tester->DLog("Total Puncture Supply Current",total_current);
  
 //MSM supply on, other supplies are off
    vi->SetVoltage("ALL_SUPPLIES",0 V,100 mA, -100 mA);
    vi->SetVoltage("VDD_MSM",vdd,1 mA, -1 mA);
    tester->WaitmSec(5);
	
	vddmsm_current = vi->MeasureAverageCurrent("VDD_MSM",num_of_ave,5.05e-6);
	tester->DLog("MSM Idle Current",vddmsm_current);
   
    vi->SetCBits("SLEEP_CBITS",VI_RELAY_OPEN);
	vi->Connect("VCNTL",VI_REMOTE);
	vi->Connect("TX_CP",VI_REMOTE);
	vi->Connect("TX_CP_HOLD",VI_REMOTE);
	vi->Connect("TX_FAQ",VI_REMOTE);
	vi->Connect("RX_CP",VI_REMOTE);
	vi->Connect("RX_CP_HOLD",VI_REMOTE);
	vi->Connect("RX_FAQ",VI_REMOTE);

    
    //Need this for remaining test
    vi->SetVoltage("ALL_SUPPLIES",vdd V,200 mA, -200 mA);

}

