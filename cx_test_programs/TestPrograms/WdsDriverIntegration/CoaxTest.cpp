// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "MathLib.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#define COAX_WAVEFORM_SIZE (4*16384)
#define COAX_HALF_WAVEFORM (2*16384)
#define COAX_AWG_WAVE_SIZE 4096

float coaxWaveform[COAX_WAVEFORM_SIZE];
float coaxFreqArray[COAX_WAVEFORM_SIZE];
float coaxMagArray[COAX_HALF_WAVEFORM];
float coaxAwgWaveform[COAX_AWG_WAVE_SIZE];
float coaxAwgWaveInv[COAX_AWG_WAVE_SIZE];
float COAX_SCALE = 0.125;
static MathLib coaxMathLib;


extern "C" TESTAPP_API void CoaxTest() 
{   //Test Program Start 
    // Start writing your test program here.

	UINT	slot,
			awgSlot,
			loopCount,
			loop,
			i;
	double	awgFreq,
			digFreq;
	float	scaleFactor;

	slot = tester->GetGParmInt("Slot");
	awgSlot = tester->GetParmInt("AwgSlot");
	loopCount = tester->GetParmInt("LoopCount");
	awgFreq = tester->GetParmFloat("AwgFreq");
	digFreq = tester->GetParmFloat("DigHsFreq");

	if (!awg->IsAwg(awgSlot))
	{
		tester->DLog(AUTONUM,"No AWG at specified slot");
		return;
	}
	if (!dighs->IsDigHs(slot))
	{
		tester->DLog(AUTONUM,"No DIGHS at specified slot");
		return;
	}


	for (i=0;i<COAX_AWG_WAVE_SIZE;i++)
	{
		coaxAwgWaveform[i] = COAX_SCALE * sin(2.0*3.14159*i/COAX_AWG_WAVE_SIZE);
		coaxAwgWaveInv[i] = coaxAwgWaveform[i] * -1.0;
	}
	for(i=0;i<COAX_WAVEFORM_SIZE;i++)
		coaxWaveform[i] = 0.0;

	dighs->BoardInit(slot,FALSE);
	int index=0;

	awg->BoardInit(awgSlot,FALSE);
	

	awg->LoadWaveform(awgSlot,AWG_DUAL_CHAN,0,4096,coaxAwgWaveform,coaxAwgWaveInv);
	
	awg->SetFS(awgSlot,AWG_DUAL_CHAN,AWG_RANGE_2V,1.0,AWG_50OHM,AWG_AUX_J1);
	awg->SetOffset(awgSlot,AWG_DUAL_CHAN,AWG_RANGE_2V,0.0,AWG_50OHM,AWG_AUX_J1);
	// just for today
	awg->Connect(awgSlot,AWG_DUAL_CHAN,AWG_AUX_J1,AWG_FILTER_5MHZ);


	awg->SetClock(awgSlot,AWG_CHAN1,AWG_CLOCK_A,awgFreq);
	awg->SetClock(awgSlot,AWG_CHAN2,AWG_CLOCK_B,awgFreq);
	awg->Start(awgSlot,AWG_DUAL_CHAN,0,COAX_AWG_WAVE_SIZE);

	// set the clock
	dighs->SetClock(slot,DIGHS_CLKSEL_REF_DDS,digFreq);
	dighs->SetRange(slot,1,1.0);
	dighs->SetFilter(slot,1,DIGHS_FILTER_NONE);

	
	// connect and measure analog bus on channel 1
	dighs->Connect(slot,DIGHS_CHAN_DUAL,DIGHS_CONN_COAX,DIGHS_RANGE_NO_CHANGE,DIGHS_FILTER_NO_CHANGE);

	tester->WaitmSec(5);
	for (loop=0;loop<loopCount;loop++)
	{
		dighs->Start(slot,DIGHS_CHAN_DUAL,0,COAX_WAVEFORM_SIZE,DIGHS_TRIGGER_CPU,FALSE);
		dighs->ReadWaveform(slot,1,0,COAX_WAVEFORM_SIZE,coaxWaveform);
		coaxMathLib.Rfft (coaxWaveform, coaxFreqArray,COAX_WAVEFORM_SIZE);
		scaleFactor = 1.0f/(float)COAX_WAVEFORM_SIZE;
		for (i=0;i<COAX_HALF_WAVEFORM;i++) 
		{
			coaxMagArray[i] = scaleFactor * \
							  sqrt(2.0) * \
							  sqrt(2.0 * (coaxFreqArray[2*i]*coaxFreqArray[2*i]+coaxFreqArray[2*i+1]*coaxFreqArray[2*i+1]));
		}

		tester->DLog(2,"Recovered Amplitude",coaxMagArray[1],COAX_SCALE-(COAX_SCALE*0.15),COAX_SCALE+(COAX_SCALE*0.15),U_V);


//		dighs->ReadWaveform(slot,2,0,COAX_WAVEFORM_SIZE,coaxWaveform);
	}
	dighs->Disconnect(slot,DIGHS_CHAN_DUAL);
	for(i=0;i<COAX_WAVEFORM_SIZE;i++)
		coaxWaveform[i] = 0.0;

	awg->Stop(awgSlot,AWG_DUAL_CHAN);

	awg->Disconnect(awgSlot,AWG_DUAL_CHAN);
}

