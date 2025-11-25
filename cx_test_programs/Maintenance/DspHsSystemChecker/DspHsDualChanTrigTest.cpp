// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "DspHsCommon.h"

#ifdef OLD_DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

const unsigned long NUM_DSPHS_POINTS = 4096;
const float			FREQ_SCLK  = 30e6;

// Test Function Prototypes
BOOL DualChanTrigTest(UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot);
BOOL TestDualChanTrig   (UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot, BOOL factoryTestMode);


extern "C" TESTAPP_API CCV_STATE DspHsDualChanTrigTest() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	awgHsClkSlot;
	UINT	digHsSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	awgHsClkSlot = GetAwgHsClkSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (awgHsClkSlot > 2) && (awgHsSlot!= awgHsClkSlot) && (digHsSlot > 2) && Initialized())
		SetPassFlag(DualChanTrigTest(awgHsSlot,awgHsClkSlot, digHsSlot));
	else
		SetPassFlag(FALSE);
}

BOOL DualChanTrigTest(UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot)
{
	BOOL		testFailed = FALSE,
				factoryTestMode;
	char		buff[128],
				test_name_buff[128],
				slot_num_buff[32];


	factoryTestMode = tester->GetGParmBool("FactoryTestMode");

	// create trace message header
	sprintf (buff,"DspHs Dual Channel Trigger Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// testing begins here
	testFailed = testFailed | TestDualChanTrig(awgHsSlot, awgHsClkSlot, digHsSlot, factoryTestMode);

	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DspHs Dual Channel Trigger Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DspHs Dual Channel Trigger Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header
	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DspHs Dual Channel Trigger Test");
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !testFailed;
}


BOOL  TestDualChanTrig   (UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot, BOOL factoryTestMode)
{

	BOOL			testFailed = FALSE;
	char			subtest_name_buff[128],
					slot_num_buff[128];
	int				fundBin;
	ULONG			numPoints;
	ULONG			startAddr;
	USHORT			loopCnt;
	double			forceVolts;
	float			*waveChan,
					*waveChan1,
					*waveChan2;
	double			margin  = 0,
					phsDiff = 0;
	UINT			sbaSlot;

	sbaSlot = SbaSlotForCageSlot(awgHsSlot);
	
	// Main Test Body
	SetupAwgHsClockSource(awgHsClkSlot, AWGHS_CHAN_1, FREQ_SCLK);
		
	//*** Setup AWGHS ***//
	awghs->BoardInit(awgHsSlot);

	// Set Clock
	awghs->SetClock(awgHsSlot,AWGHS_CLKSEL_EXT_SYS, FREQ_SCLK);
			
	// Connect Channel 1+2 to Coax Output
	forceVolts = 0.0f;
	awghs->SetOffsetReference (awgHsSlot, AWGHS_CHAN_DUAL, AWGHS_OFFSET_REF_GND);
	awghs->SetRange (awgHsSlot, AWGHS_CHAN_DUAL, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, AWGHS_CHAN_DUAL, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, AWGHS_CHAN_DUAL, (float)forceVolts);
	awghs->SetGain(awgHsSlot, AWGHS_CHAN_DUAL, 0.5f);
	awghs->Connect  (awgHsSlot, AWGHS_CHAN_DUAL, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	// Generate Waveform
	numPoints = NUM_DSPHS_POINTS;
	waveChan = new float[numPoints];
	CreateSquareWave (numPoints, waveChan);

	// Load Waveform into Memories
	startAddr = 0x00000000;
	loopCnt  = 0x0000;  // Loop Infinite

	awghs->LoadWaveform (awgHsSlot, AWGHS_CHAN_DUAL, startAddr, numPoints, waveChan, waveChan);
	delete[] waveChan;

	//*** Setup DIGHS ***//
	dighs->BoardInit(digHsSlot);

	// Calculate Measure Bin; Setup Measurement
	fundBin	= 1;
	dighs->MeasureSetup(digHsSlot, DIGHS_CHAN_DUAL, DIGHS_TIME, 0);

	// Set Clock
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_EXT_SYS, FREQ_SCLK);

	// Connect Digitizer to Coax Inputs
	dighs->Connect(digHsSlot, DIGHS_CHAN_DUAL, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);
	tester->WaitmSec(1);

	// Setup SBA To Generate SyncBus Trigger
	tester->SyncBusMasterEnable(sbaSlot,SYNCBUS_LINE_1);

	//*** Start AWGHS ***//
  	awghs->Start(awgHsSlot, AWGHS_CHAN_DUAL, startAddr, numPoints, loopCnt, AWGHS_TRIGGER_SYNC_1);
  	tester->WaitmSec(10);
	//*** Start DIGHS ***//
	dighs->Start(digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, DIGHS_TRIGGER_SYNC_1, TRUE);

	// Generate SyncBus Trigger
	tester->TriggerSyncBus(sbaSlot, SYNCBUS_LINE_1);

	// Read Waveform Data
	waveChan1 = new float[NUM_DSPHS_POINTS];
	waveChan2 = new float[NUM_DSPHS_POINTS];
   	dighs->ReadWaveform (digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, waveChan1, waveChan2);

	float *nChan1;
	float *nChan2;
	nChan1 = new float[NUM_DSPHS_POINTS];
	nChan2 = new float[NUM_DSPHS_POINTS];

	// normalized waveform will be in the form of a square wave with a transition
	// from approximately -1.0 to +1.0, typical is -0.9x .. +0.9x
	NormalizeData (waveChan1, nChan1, NUM_DSPHS_POINTS);
	NormalizeData (waveChan2, nChan2, NUM_DSPHS_POINTS);
			
	// Find Rising Edge of Channel 1 Waveform
	int lastMin1 = -1;
	int lastMin2 = -1;
	BOOL risingEdgeDetect1 = FALSE;
	BOOL risingEdgeDetect2 = FALSE;
	float minThreshold = 0.0f;
	ULONG	i,
			sampleWidth=1;

	float diff1,diff2;
	for (sampleWidth = 1;(sampleWidth < 4 && (risingEdgeDetect1==0 && risingEdgeDetect2==0));sampleWidth++)
	{
		for (i=0;i<numPoints-sampleWidth;i++)
		{
			diff1 = nChan1[i+sampleWidth]-nChan1[i];
			diff2 = nChan2[i+sampleWidth]-nChan2[i];
			// detect the rising edge in the normalized waveform
			// 1.5 should be the largest difference in this waveform
			if ((diff1 > 1.5f)&&risingEdgeDetect1==0)
				lastMin1 = i,risingEdgeDetect1=1;
			if ((diff2 > 1.5f)&&risingEdgeDetect2==0)
				lastMin2 = i,risingEdgeDetect2=1;
		}
	}

	if ((lastMin1 != lastMin2) || (!risingEdgeDetect1) || (!risingEdgeDetect2)) {
		tester->SetFailed();
		testFailed = TRUE;
	}

	// DLOG Last Minimums
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d, SampleWidth %d", awgHsSlot, digHsSlot, sampleWidth-1);
	sprintf (subtest_name_buff, "  Channel 1 Last Minimum Before Threshold");
	tester->DLog(AUTONUM, subtest_name_buff, lastMin1,U_NULL, slot_num_buff);
	if (testFailed)
		tester->SetFailed();
	sprintf (subtest_name_buff, "  Channel 2 Last Minimum Before Threshold");
	tester->DLog(AUTONUM, subtest_name_buff, lastMin2,U_NULL, slot_num_buff);
			
	// Clean Up
	delete [] nChan1;
	delete [] nChan2;
	delete [] waveChan1;
	delete [] waveChan2;

	// Disconnect AWGHS
	awghs->Stop(awgHsSlot, AWGHS_CHAN_DUAL);
	awghs->SetFilter(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,AWGHS_CHAN_DUAL);
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);


	// Disconnect DIGHS
	dighs->Start(digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, TRUE);
	dighs->Disconnect(digHsSlot, DIGHS_CHAN_DUAL);

	return testFailed;
}


