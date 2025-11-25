// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "RFT6100.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Setup_DAC_Digital() 
{   // 
//{ TestScape Parameters Auto Generated
	double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
	
	float vol = 0.0 V;
    float i_load = 0 uA;
	char buf[256];

   	ddp->PatternCurrent(tester->GetFilePath("Patterns\\SINE_192KHz.do",buf));
 
	ddp->ClockSelect("ALL_DAC_INPUTS",DDP_T0);
   	ddp->PinRelay("ALL_DAC_INPUTS",DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay("ALL_DAC_INPUTS",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
	ddp->SetUserPinControl("ALL_DAC_INPUTS",DDP_DATA_LOW);
    
 	ddp->SetRef("ALL_DAC_INPUTS",DDP_VIL,vol);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_VIH,vdd);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_VOL,0.5 V);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_VOH,vdd-0.5 V);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_IOL,i_load);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_IOH,i_load);
	ddp->SetRef("ALL_DAC_INPUTS",DDP_VC,vdd/2.0);

	ddp->Format("ALL_DAC_INPUTS",DDP_NRZ);
 	ddp->Format("DAC_CLK",DDP_RZ);
 
	ddp->Delays("ALL_DAC_INPUTS","timing2", DDP_HIZ, 0.0 ns, 1000 ns);
 	ddp->Delays("ALL_DAC_INPUTS","timing2", DDP_DRIVE, 0 ns, 200 ns);
 	ddp->Delays("DAC_CLK","timing2", DDP_DRIVE, 20 ns,35 ns);

   	ddp->ClearAFR("ALL_DAC_INPUTS");

}

