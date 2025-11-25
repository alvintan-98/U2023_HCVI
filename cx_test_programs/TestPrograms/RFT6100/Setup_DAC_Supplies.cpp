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

extern "C" TESTAPP_API void Setup_DAC_Supplies() 
{   // 
//{ TestScape Parameters Auto Generated
	double dac_supply_voltage = GetParmFloat ("dac_supply_voltage");
//} TestScape Parameters

// Start writing your test function here.

   
// DAC supplies are powered up
	vi->Connect("DAC_SUPPLY",VI_REMOTE);
    vi->SetVoltage("DAC_SUPPLY",dac_supply_voltage,100 mA,-100 mA);

}

