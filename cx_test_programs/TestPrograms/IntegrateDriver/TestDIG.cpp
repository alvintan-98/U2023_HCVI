// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include <math.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const double TWO_PI = 8.0*atan(1.0);

#define ARRAY_SIZE  16384
float in[ARRAY_SIZE], out[ARRAY_SIZE];
float in2[ARRAY_SIZE];

extern "C" TESTAPP_API void TestDIG() 
{   //Test Program Start 
    // Start writing your test program here.

	double arg;
	float freq;
	char outStr[128], commentStr[128];
	UINT digSlot = tester->GetGParmInt("DigSlot");
	UINT awgSlot = tester->GetGParmInt("AwgSlot");

	dig->BoardInit(digSlot);
	awg->BoardInit(awgSlot);

	for (int i=0;i<ARRAY_SIZE;i++)
	{
		out[i] = sin (TWO_PI * i / ARRAY_SIZE);
	}

	awg->Connect(awgSlot,3,AWG_ABUS_SINGLE_ENDED_POS,AWG_FILTER_BYPASS);
	dig->Connect(digSlot,3,DIG_ABUS_SINGLE_ENDED_POS,DIG_NO_FILTER,DIG_RANGE_1V,DIG_DC_COUPLED,DIG_IMPED_HIGH);
	awg->LoadWaveform(awgSlot,3,0,ARRAY_SIZE,out,out);
	awg->SetFS(awgSlot,3,2.0,2.0,AWG_50OHM,AWG_ABUS_SINGLE_ENDED_POS);
	awg->SetOffset(awgSlot,3,2.0,0.0,AWG_50OHM,AWG_ABUS_SINGLE_ENDED_POS);

	awg->SetClock(awgSlot,3,DSP_CLOCK_A,4.096E+006);
	dig->SetClock(digSlot,3,DSP_CLOCK_A,4.096E+006);
	awg->SelectClock(awgSlot,3,DSP_CLOCK_A);
	dig->SelectClock(awgSlot,3,DSP_CLOCK_A);

	dig->SetTimeout(digSlot,3,1.0);

	i = 1000000;
	freq = (float) i;
	awg->Start(awgSlot,3,0,ARRAY_SIZE);
	for (int j=0;i<25000000;i+=10009,j++)
	{
		dig->Start(digSlot,3,0,ARRAY_SIZE);
		if (STISTATUS_ERROR == dig->ReadWaveform(digSlot,3,0,ARRAY_SIZE,in,in2))
		{
			sprintf(outStr,"Fail at Sample Freq: %f",freq);
			tester->DLog(AUTONUM,outStr);
		}
		if (0==i%25)
		{
			sprintf(outStr,"Freq = %d",i);
			sprintf(commentStr,"Samples = %d",j+1);
			tester->DLog(AUTONUM,outStr,commentStr);
		}
		freq = (float) i;
		if (freq > 25e+06)
			freq = 25e+06;

		dig->SetClock(digSlot,3,DSP_CLOCK_A,freq);

	}

	awg->Stop(awgSlot,1);
	awg->BoardInit(awgSlot);
	dig->BoardInit(digSlot);

}

