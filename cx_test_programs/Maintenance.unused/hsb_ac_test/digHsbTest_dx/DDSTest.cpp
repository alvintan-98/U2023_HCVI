// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "digHsbTest.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

extern "C" TESTAPP_API void DDSTest() 
{   // DDS test
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
    int slot = GetSlotNumber(DIGHSB);
	//DigHsbSet10MHzClock(slot,DIGHSB_INT_10MHZ);
	double dds_fr_freq = pow(2,28); //268.435456 MHz
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,(dds_fr_freq)/4.0);
	WaitmSec(1);

	int k;
	double sampleFreq;
	for (k=0;k<=40;k++)
	{
		double pllFreq = double(k)*5.137397782e6+200e6;
		double frDDSFreq =  pllFreq/16;
		sampleFreq = pllFreq/4.0;
		sampleFreq = 102.4e6;
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,sampleFreq);
		tester->WaitmSec(1.0);
		
		sampleFreq = 81.92e6;
		dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,sampleFreq);
		tester->WaitmSec(1.0);
		
		frDDSFreq = 10e6;
		//dighsb->WriteRegister(slot,DIGHSB_CLK_DIV, &readData);  
        DigHsbDdsSetFrequency(slot,DIGHSB_DIV_DDS,frDDSFreq); //pwr2 dds
		DigHsbDdsSetFrequency(slot,DIGHSB_FREQ_DDS,frDDSFreq);
    	//frDDSFreq = frDDSFreq + 500e3;
		tester->WaitmSec(1);
		long long tw = 0;
		tw = DigHsbReadDDS(slot,DIGHSB_DIV_DDS);
		tw = DigHsbReadDDS(slot,DIGHSB_FREQ_DDS);
		tester->WaitmSec(1);
		WaitmSec(1);
	}
}

