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

extern "C" TESTAPP_API void Measure_ISET_current() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    double iset_current;
    double iset_voltage;
    

    vi->SetCBits("I_SET",VI_RELAY_CLOSE);
	vi->SetCurrent("I_SET",0 mA, 2.85 V , 0 V,VI_RANGE_AUTO);
    tester->WaitmSec(2);
	iset_voltage = vi->MeasureAverageVoltage("I_SET",100,5.05 us);
	iset_current = iset_voltage/11e3; //Ohms
	tester->DLog("ISET Supply Current",iset_current);
	
    vi->SetCBits("I_SET",VI_RELAY_OPEN);
	vi->SetCurrent("I_SET",0  mA, 4 V, -1 V);
 
}

