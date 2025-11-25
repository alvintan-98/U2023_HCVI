// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#include "awgHsb/awgHsbIdriver.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void AwgChecks() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    int slot = tester->GetModeVarInt("SLOT");
	unsigned int chan1 = 1;
	unsigned int chan2 = 2;
	STEPREG chanAdrOffset = 0x0;
	STEPREG readDataMem;

	awghsb->BoardInit(slot,true,false);
	//AwgHsbSetDDS(slot,AWGHSB_DIV_DDS, 0x098968000000);
	//AwgHsbSetDDS(slot,AWGHSB_DIV_DDS, 0x0A0F2094F228);

	double dds_fr_freq = 100 MHz; 
	awghsb->SetClock(slot,AWGHSB_CLKSEL_DDS,(dds_fr_freq));
	//awghsb->SelectClock(slot,AWGHSB_CLKSEL_DDS);

	//AwgHsbSet10MHzClock(slot,AWGHSB_INT_10MHZ);  

	awghsb->WriteRegister(slot,AWGHSB_DMA_TEST,0x1234);
    awghsb->ReadRegister(slot,AWGHSB_DMA_TEST,&readDataMem);
	

}

