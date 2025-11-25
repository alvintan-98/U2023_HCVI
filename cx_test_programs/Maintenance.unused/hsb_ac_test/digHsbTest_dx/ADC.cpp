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

extern "C" TESTAPP_API void ADC() 
{   // 
//{ TestScape Parameters Auto Generated
	//int slot = tester->GetParmInt("SLOT");
	int slot = GetSlotNumber(DIGHSB);
	//if ( !(slot && g_initialized) )
    //return;
	int chan = tester->GetParmInt("CHANNEL");

//} TestScape Parameters

// Start writing your test function here.
	    //02_23_06 Add to debug noise issue 
    DIGHSB_RANGE range    = DIGHSB_RANGE_2_5V;
    DIGHSB_FILTER filter  = DIGHSB_FILTER_BYPASS;
	DIGHSB_CONN_TYPE connect = DIGHSB_CONN_DUT_SE_P_A;
	
	
    dighsb->Connect(slot,chan,DIGHSB_CONN_DUT_SE_P_A,range,filter);
   
    double sampleFreq = 65.536 MHz;
    dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
    int N = 1024; //64*1024;
    float fArray[1024];
    dighsb->Start(slot, chan, 0, N, DIGHSB_TRIGGER_CPU, FALSE);
	tester->WaitmSec(200);
    dighsb->ReadWaveform(slot, chan, 0, N, fArray);	 
    float *MagTemp  = new float[N/2];
	LogdBm(N,50, fArray ,MagTemp);
    delete(MagTemp);
	
	
	
	//debug cal issue
/*	dighsb->Connect(slot,chan,DIGHSB_CONN_DUT_SE_P_A,range,filter);
    DigHsbConnectDUTToGnd(slot, chan, connect);
    double sampleFreq = 65.536 MHz;
    dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS, sampleFreq);
    int N = 64*1024;
    float fArray[64*1024];
    dighsb->Start(slot, chan, 0, N, DIGHSB_TRIGGER_CPU, FALSE);
		tester->WaitmSec(200);
    dighsb->ReadWaveform(slot, chan, 0, N, fArray, NULL);	 
    float *MagTemp  = new float[N/2];
		LogdBm(N,50, fArray ,MagTemp);
    delete(MagTemp);
  */
  //=============================================
    double dds_fr_freq = 100 MHz; // FR DDS sets the internal sample clock
	dighsb->SetClock(slot,DIGHSB_CLKSEL_DDS,(dds_fr_freq));
	dighsb->SelectClock(slot,DIGHSB_CLKSEL_DDS);

	DigHsbSetOffsetReference(slot,chan,DIGHSB_OFFSET_GND,0.0);
	dighsb->Connect(slot,chan,connect,range,filter);

	float adc = DigHsbReadADC(slot,chan);
	//DigHsbReadADCFifo( slot,chan, dataArray );

	//range   = DIGHSB_RANGE_310MV;  
	//dighsb->Connect(slot,chan,connect,range,filter);
	//adc = DigHsbReadADC(slot,chan);
	//DigHsbReadADCFifo( slot,chan, dataArray );
}

