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

extern "C" TESTAPP_API void Continuity() 
{   // 
	//{ TestScape Parameters Auto Generated
	//} TestScape Parameters
	
	// Start writing your test function here.
	
    float current_forced = 250 uA;
    float current_forced2 = 8 uA;
	
	double results[10];
	
	vi->SetCBits("ALL_OVI_CBITS",VI_RELAY_CLOSE);
	
    vi->GateOn("OVI_CONTINUITY");
    vi->Connect("OVI_CONTINUITY",VI_REMOTE);
	
	// Set Supplies to 0V
    vi->SetVoltage("ALL_SUPPLIES",0.0 V,100 mA, -100 mA);
	
	
	// Measure positive diode
	ddp->PinRelay("DIGITAL_CONTINUITY",DDP_DRIVER_CONNECT,DDP_RELAY_OPEN);
	ddp->PinRelay("DIGITAL_CONTINUITY",DDP_DUT_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay("DIGITAL_CONTINUITY",DDP_PMU_CONNECT,DDP_RELAY_CLOSE);
	ddp->PMUSetMeasureV("DIGITAL_CONTINUITY",DDP_I_RANGE_1MA,current_forced);
//	tester->WaitmSec(3);
	DdpPMUMeasurePinGroup("DIGITAL_CONTINUITY",results,1 ms);

	PinGroupDLogDiffLimits("Digital Continuity Pos Diode Pin","DIGITAL_CONTINUITY", results);
	// Measure negative diode
	ddp->PMUSetMeasureV("DIGITAL_CONTINUITY",DDP_I_RANGE_1MA,-current_forced);
//	tester->WaitmSec(5);
	DdpPMUMeasurePinGroup("DIGITAL_CONTINUITY",results,1 ms);
	
	ddp->PMUSetMeasureI("DIGITAL_CONTINUITY",DDP_I_RANGE_1MA,0.0);
	ddp->PinRelay("DIGITAL_CONTINUITY",DDP_PMU_CONNECT,DDP_RELAY_OPEN);
	
	PinGroupDLog("Digital Continuity Neg Diode Pin","DIGITAL_CONTINUITY", results);
    
	// Test Positive Diode with OVIs    
    vi->SetCurrent("OVI_CONTINUITY",current_forced,2.0 V,-2.0 V);
	tester->WaitmSec(3);
	ViMeasureVoltage("OVI_CONTINUITY",results);
	PinGroupDLogDiffLimits("OVI Continuity Pos Diode Pin","OVI_CONTINUITY", results);
	
	// Test Negative Diodes with OVIs
    vi->SetCurrent("OVI_CONTINUITY",-current_forced,2.0 V,-2.0 V);
	tester->WaitmSec(3);
	ViMeasureVoltage("OVI_CONTINUITY",results);
	PinGroupDLogDiffLimits("OVI Continuity Neg Diode Pin","OVI_CONTINUITY", results);
	
	vi->SetCurrent("OVI_CONTINUITY",0 mA,2.0 V,-2.0 V);
	
    // Setup OVI inputs and outputs for test
	vi->SetVoltage("OVI_INPUTS",0 V,200 mA, -200 mA);
	vi->SetCurrent("OVI_OUTPUTS",0 mA,4.0 V,-1.0 V);
}

