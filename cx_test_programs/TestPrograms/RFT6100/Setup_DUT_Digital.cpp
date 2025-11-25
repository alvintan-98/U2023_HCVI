// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Setup_DUT_Digital() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.

	float vol = 0.0 V;
    float i_load = 0 uA;

	ddp->ClockSelect("ALL_DIGITAL_PINS",DDP_T0);
	ddp->SetPatternPinControl("DIGITAL_INPUTS",DDP_DRIVER_ON);
	ddp->SetPatternPinControl("DIGITAL_INPUTS",DDP_DATA_LOW);
	ddp->SetPatternPinControl("DIGITAL_OUTPUTS",DDP_DRIVER_OFF);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_VIL,vol);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_VIH,vdd);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_VOL,0.5 V);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_VOH,vdd-0.8 V);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_IOL,i_load);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_IOH,i_load);
	ddp->SetRef("SBI_DATA",DDP_IOL,3 mA);
	ddp->SetRef("SBI_DATA",DDP_IOH,3 mA);
	ddp->SetRef("ALL_DIGITAL_PINS",DDP_VC,vdd/2.0);
	ddp->PinRelay("ALL_DIGITAL_PINS",DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay("ALL_DIGITAL_PINS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);

 	ddp->SetRef("VCO_DB_Enable",DDP_VIL,vol);
	ddp->SetRef("VCO_DB_Enable",DDP_VIH,vdd);
 	ddp->PinRelay("VCO_DB_Enable",DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay("VCO_DB_Enable",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
	
	ddp->Format("DIGITAL_INPUTS",DDP_NRZ);
 	ddp->Format("SBI_CLOCK",DDP_RO);
     
	ddp->Delays("ALL_DIGITAL_PINS","timing1", DDP_HIZ, 0.0 ns, 1000 ns);
 	ddp->Delays("DIGITAL_INPUTS","timing1", DDP_DRIVE, 0 ns, 100 ns);
 	ddp->Delays("DIGITAL_OUTPUTS","timing1", DDP_COMPARE, 300 ns,500 ns);
    
  
// 1MHz Setup
//	ddp->Delays("SBI_CLOCK","timing1",DDP_DRIVE, 0 ns, 500 ns);
// 	ddp->Delays("SBI_DATA","timing1",DDP_DRIVE, 250 ns, 600 ns);
//	ddp->Delays("SBI_DATA","timing1",DDP_COMPARE, 500 ns,600 ns);
// 	ddp->Delays("SBI_CLOCK","timing1",DDP_HIZ, 250 ns,1250 ns);
 

// 5MHz Setup 
//	ddp->Delays("SBI_CLOCK","timing1",DDP_DRIVE, 0 ns, 106 ns);
// 	ddp->Delays("SBI_DATA","timing1",DDP_DRIVE, 210 ns, 600 ns);
//	ddp->Delays("SBI_DATA","timing1",DDP_COMPARE, 200 ns,210 ns);
// 	ddp->Delays("SBI_CLOCK","timing1",DDP_HIZ, 20 ns,1250 ns);

// 10MHz Setup 
	ddp->Delays("SBI_CLOCK","timing1",DDP_DRIVE, 0 ns, 53 ns);
 	ddp->Delays("SBI_DATA","timing1",DDP_DRIVE, 70 ns, 600 ns);
	ddp->Delays("SBI_DATA","timing1",DDP_COMPARE, 70 ns,80 ns);
	ddp->Delays("SBI_CLOCK","timing1",DDP_HIZ, 0 ns,1250 ns);
	
	ddp->ClearFails();
	ddp->ClearAFR("ALL_DIGITAL_PINS");
	ddp->UnMaskChannels("ALL_DIGITAL_PINS");
   
}

