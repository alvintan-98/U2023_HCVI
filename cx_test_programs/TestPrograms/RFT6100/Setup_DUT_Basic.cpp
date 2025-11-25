// ////////////////////////////////////////////////////////////////////////-
// TestScape test function file.
// ////////////////////////////////////////////////////////////////////////- 

#include "StdAfx.h"
#include "TestExecApi.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void Setup_DUT_Basic() 
{   // 
//{ TestScape Parameters Auto Generated
    double vdd = GetParmFloat ("VDD");
//} TestScape Parameters

// Start writing your test function here.
   float tcxo_power = -10 dBm;

// close ovi cbit 11 cbit // connect RF Port 1 to RFLO
// open ovi cbit 11 cbit // closed PLL Loop
	vi->SetCBits("ALL_OVI_CBITS",VI_RELAY_OPEN);
    
// All DUT supplies are powered up
	vi->SetVoltage("ALL_SUPPLIES",vdd,100 mA,-100 mA);
   
// Set TEST pin low
	ddp->SetUserPinControl("TEST",DDP_DRIVER_ON);
	ddp->SetUserPinControl("TEST",DDP_DATA_LOW);

// Set TXON pin low
  	ddp->SetUserPinControl("TX_ON",DDP_DRIVER_ON);
  	ddp->SetUserPinControl("TX_ON",DDP_DATA_HIGH);
	
// Set TCXO to 19.2MHZ, 0.8Vpp

// Terminate CELL pin
	QBOX_PORT CELL_PORT = QBOX_PORT18;
	rf16->MeasureQBoxSetup(CELL_PORT,QBOX_THRU,0.0 dBm,1 MHz,RF16_3KHZ_BW);
}

