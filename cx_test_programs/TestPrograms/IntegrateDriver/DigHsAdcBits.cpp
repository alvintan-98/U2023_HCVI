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

#define OVI_SLOT			2
#define DIGHS_SA_FREQ		62.5E+006
#define WAVESIZE			1024
#define NUM_PATTERNS		13

USHORT binaryArray[WAVESIZE];
float  array[WAVESIZE];

const float ADC_RESOLUTION = 1.0f / 2048.0f;
const float OFFSET_THRESHOLD = 100.0e-03f;

const USHORT patterns[NUM_PATTERNS] = 
{
	0x0000,
	0x0001,
	0x0002,
	0x0004,
	0x0008,
	0x0010,
	0x0020,
	0x0040,
	0x0080,
	0x0100,
	0x0200,
	0x0400,
	0x0555
};


extern "C" TESTAPP_API void DigHsAdcBits() 
{   //Test Program Start 
    // Start writing your test program here.

	UINT	slot,
			i,
			j,
			foundPattern,
			iteration;
	float	voltage,
			currentSet,
			endVoltage,
			offset,
			signState;
	char	testNameStr[128];
    USHORT	patternToMatch;
	short   value;
	STISTATUS status;


	slot = tester->GetGParmInt("Slot");
	ovi->BoardInit(OVI_SLOT);
	status = dighs->BoardInit(slot,FALSE);
	sprintf(testNameStr,"DIGHS Slot %d returns %d",slot,status);
	TraceMessage(testNameStr,MESSAGE_TYPE_INFO);

	dighs->MeasureSetup(slot,DIGHS_CHAN_1,DIGHS_TIME,0,DIGHS_SA_FREQ);
	dighs->Connect(slot,DIGHS_CHAN_1,DIGHS_CONN_ABUS_SE_P,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);
	ovi->ConnectAnalog(OVI_SLOT,OVI_CHAN1,OVI_LOCAL);
	ovi->ConnectLocalGroundSense (OVI_SLOT, VI_RELAY_CLOSE);

	for (j=0; j<(2 * NUM_PATTERNS); j++)
	{
		foundPattern = 0;
		if (j < NUM_PATTERNS)
			patternToMatch = patterns[j];
		else
			patternToMatch = (~patterns[j%NUM_PATTERNS] & 0x0FFF);

		value = (short)(patternToMatch << 4);
		voltage = (float)(value >> 4) / 2048.0f;

		
		
		/*
		voltage = voltage - (100.0f * ADC_RESOLUTION);  // ~50 mV offset tolerance
		endVoltage = voltage + 0.1f;
		*/


		offset = 0.0f;
		iteration = 0;
		signState = 1.0f;
		while (fabs(offset) < OFFSET_THRESHOLD && !foundPattern)
		{
			currentSet = voltage / 50.0f;

			ovi->GateOff(OVI_SLOT,OVI_CHAN1);
			ovi->SetCurrent(OVI_SLOT,OVI_CHAN1,currentSet,1.1,-1.1);
			ovi->GateOn(OVI_SLOT,OVI_CHAN1);
			ovi->WaituSec(100);

			dighs->Start(slot,DIGHS_CHAN_1,0,WAVESIZE,DIGHS_TRIGGER_CPU,FALSE);
			//dighs->ReadWaveform(slot,DIGHS_CHAN_1,0,WAVESIZE,array,NULL);
			dighs->ReadBinaryData(slot,DIGHS_CHAN_1,0,WAVESIZE,binaryArray);
			for (i=0;i<WAVESIZE;i++)
			{
				if (binaryArray[i] == patternToMatch)
				{
					foundPattern = 1;
					break;
				}
			}
			iteration++;
			signState *= -1.0f;
			offset = signState * (iteration * ADC_RESOLUTION);
			voltage += offset;
		}
		sprintf(testNameStr,"Pattern 0x%04x match test",patternToMatch);
		tester->DLog(AUTONUM,testNameStr,foundPattern,1,1,U_INT);
	}

	ovi->Disconnect(OVI_SLOT,OVI_CHAN1);
	ovi->BoardReset(OVI_SLOT);
	dighs->Disconnect(slot,DIGHS_CHAN_1);
	dighs->BoardInit(slot);

	ovi->ConnectLocalGroundSense (OVI_SLOT, VI_RELAY_OPEN);
}

