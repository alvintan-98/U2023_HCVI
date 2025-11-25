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
#define WAVEFORM_SIZE 4*16384
//unsigned long WAVEFORM_SIZE = 3125;

float waveform[65536/*WAVEFORM_SIZE*/];
float	awgWaveformSin[1024];
float	awgWaveformSquare[1024];
float	awgWaveInv[1024];
float   *pAwgWaveform;
float   SCALE = 0.0625;
unsigned short chanData[65536/*WAVEFORM_SIZE*/];
extern "C" TESTAPP_API void AnalogBusConnect() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	slot,
			awgSlot;
	double	awgFreq,
			wdsFreq;
	UINT	connection;
	UINT	channel,
			loopCount,
			j;
	BOOL	disableCal;
	StiDigHsBoard *board;
	CCV_STATE prevCalState;



	slot = tester->GetGParmInt("Slot");
	awgSlot = tester->GetParmInt("AwgSlot");
	channel = tester->GetParmInt("Channel");
	awgFreq = tester->GetParmFloat("AwgFreq");
	wdsFreq = tester->GetParmFloat("WdsFreq");
	connection = tester->GetParmInt("Connection");
	disableCal = tester->GetParmBool("DisableCal");
	loopCount = tester->GetParmInt("LoopCount");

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

	if (connection > 2)
	{
		tester->DLog(AUTONUM,"connection must be == {0..2}");
		return;
	}

	for (int i=0;i<1024;i++)
	{
		//if (i<512)
		//	awgWaveform[i] = 0.5;
		//else
		//	awgWaveform[i] = -0.5;

		awgWaveformSin[i] = SCALE * sin(2.0*3.14159*i/1024);
		awgWaveformSquare[i] = SCALE * ((i < 512)?+1.0:-1.0);
		awgWaveInv[i] = awgWaveformSin[i] * -1.0;
	}
	for(i=0;i<WAVEFORM_SIZE;i++)
		waveform[i] = 0.0;

	dighs->BoardInit(slot,FALSE);
	int index=0;
	if (disableCal)
	{
		prevCalState = dighs->GetCalibrationState(slot);
		board = (StiDigHsBoard *) dighs->GetBoard(slot);
		board->SetCalibrated(CCV_NOT_RUN);
	}


	awg->BoardInit(awgSlot,FALSE);

	for (j=0;j<loopCount;j++)
	{

		if ((j%2)==0)
			pAwgWaveform = awgWaveformSin;
		else
			pAwgWaveform = awgWaveformSquare;

		// connect analog bus
		awg->Connect(awgSlot,channel,AWG_SINGLE_ENDED_POS,AWG_FILTER_5MHZ);
		
		// just for today
		// awg->Connect(awgSlot,channel,AWG_AUX_J1,AWG_FILTER_5MHZ);

		awg->AbusConnect(awgSlot,channel,AWG_ABUS_SINGLE_ENDED_POS);
		awg->LoadWaveform(awgSlot,channel,0,1024,pAwgWaveform,awgWaveInv);
		awg->SetOffset(awgSlot,channel,AWG_RANGE_2V,0.0,AWG_IMPED_HIGH,AWG_SINGLE_ENDED_POS);

		awg->SetClock(awgSlot,channel,AWG_CLOCK_A,awgFreq);
		awg->SetClock(awgSlot,channel,AWG_CLOCK_B,awgFreq);
		awg->Start(awgSlot,channel,0,1024);

		// set the clock
		dighs->SetClock(slot,DIGHS_CLKSEL_REF_DDS,wdsFreq);
		
		// connect and measure analog bus on channel 1
		dighs->SetRange(slot,1,0.25);
		dighs->SetFilter(slot,1,DIGHS_FILTER_32MHZ);
		dighs->Connect(slot,1,/*(DIGHS_CONN_TYPE)(connection+6)*/DIGHS_CONN_DUT_DIFF_A,DIGHS_RANGE_NO_CHANGE,DIGHS_FILTER_NO_CHANGE);
		dighs->SetOffsetReference(slot,1,DIGHS_OFFSET_GND);
		tester->WaitmSec(5);
		dighs->Start(slot,1,0,WAVEFORM_SIZE,DIGHS_TRIGGER_CPU,FALSE);
		dighs->ReadWaveform(slot,1,0,WAVEFORM_SIZE,waveform);
	
		dighs->Start(slot,1,0,WAVEFORM_SIZE,DIGHS_TRIGGER_CPU,FALSE);
		dighs->ReadWaveform(slot,1,0,WAVEFORM_SIZE,waveform);

		dighs->Disconnect(slot,1);
		for(i=0;i<WAVEFORM_SIZE;i++)
			waveform[i] = 0.0;
		// connect and measure analog bus on channel 2
		dighs->Connect(slot,2,DIGHS_CONN_TYPE (connection+6),DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);
		//dighs->WriteRegister(slot,
		tester->WaitmSec(5);
		dighs->Start(slot,2,0,WAVEFORM_SIZE,DIGHS_TRIGGER_CPU,FALSE);
		dighs->ReadWaveform(slot,2,0,WAVEFORM_SIZE,waveform);
		dighs->Disconnect(slot,2);


		awg->Stop(awgSlot,channel);
		awg->Disconnect(awgSlot,channel);
	}
	
	if (disableCal && board)
	{
		board->SetCalibrated(prevCalState);
	}

}

