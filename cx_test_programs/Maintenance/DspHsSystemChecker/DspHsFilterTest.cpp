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

const int		NUM_DSPHS_POINTS	= 65536;
const int		NUM_MEAS	= 5;
const float		FREQ_SCLK   = 125e6;

const int	BIN_AWGHS_NFILT[NUM_MEAS] = {
//				   1,	//  
				 100,   //  0.190MHz
//				1049,	//  2.00080872 MHz
//				2099,   //  4.00352478 MHz
				3163,	//  6.03294373 MHz
//				4201,	//  8.01277161 MHz
//				5261,	// 10.03456116 MHz
//				6299,	// 12.01438904 MHz
				7349,	// 14.01710510 MHz
//				8389,	// 16.00074768 MHz
//				9439,	// 18.00346375 MHz
//			   10487,   // 20.00236511 MHz
			   11549,	// 22.02796936 MHz
//			   12589,	// 24.01161194 MHz
//			   13633,	// 26.00288391 MHz
//			   14683,	// 28.00559998 MHz
			   15731	// 30.00450135 MHz
			};

const int	BIN_AWGHS_10FILT[NUM_MEAS] = {
//				   1,	//  0.99754333 MHz
			     100,	//  0.190 MHz
				3163,	//  6.03294373 MHz
				5783,	// 11.03019714 MHz
				8663,	// 16.52336121 MHz
			   12589	// 24.01161194 MHz
			};

const int	BIN_AWGHS_22FILT[NUM_MEAS] = {
//				   1,	//  0.99754333 MHz
				 100,	//  0.99754333 MHz
				7349,	// 14.01710510 MHz
			   12589,	// 24.01161194 MHz
			   18353,	// 35.00556946 MHz
			   18869	// 35.98976136 MHz
			};

const int	BIN_DIGHS_NFILT[NUM_MEAS] = {
//				   1,	//  
				 100,	//  190KHz
				3163,	//  6.03294373 MHz
				7349,	// 14.01710510 MHz
			   11549,	// 22.02796936 MHz
			   15731	// 30.00450135 MHz
			};

const int	BIN_DIGHS_32FILT[NUM_MEAS] = {
//				   1,	//  
				 100,	//  
				3163,	//  6.03294373 MHz
				7349,	// 14.01710510 MHz
			   11549,	// 22.02796936 MHz
			   14419	// 27.50205994 MHz
//			   14683	// 28.00559998 MHz
			};

const int	BIN_DIGHS_65FILT[NUM_MEAS] = {
//				   1,	//  
				 100,	//  
				3163,	//  6.03294373 MHz
				7349,	// 14.01710510 MHz
			   11549,	// 22.02796936 MHz
			   15731	// 30.00450135 MHz
			};


const float FILT_10_LO = 11.5e6;
const float FILT_10_HI = 16.0e6;
const float FILT_22_LO = 25.0e6;
const float FILT_22_HI = 32.0e6;
const float FILT_32_LO = 30.0e6;
const float FILT_32_HI = 35.0e6;
const float FILT_65_LO = 61.0e6;
const float FILT_65_HI = 75.0e6;

BOOL FilterTest(UINT awgHsSlot, UINT digHsSlot);
BOOL TestAwgHsFilter (UINT awgHsSlot, UINT digHsSlot, UINT chan, AWGHS_FILTER filter);
BOOL TestDigHsFilter (UINT awgHsSlot, UINT digHsSlot, UINT chan, DIGHS_FILTER filter);


extern "C" TESTAPP_API CCV_STATE DspHsFilterTest() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	digHsSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (digHsSlot > 2) && Initialized())
		SetPassFlag(FilterTest(awgHsSlot,digHsSlot));
	else
		SetPassFlag(FALSE);
}


BOOL FilterTest(UINT awgHsSlot, UINT digHsSlot)
{
	BOOL		testFailed = FALSE,
	    		testChan1,
				testChan2;

	char		buff[128],
				test_name_buff[128],
				slot_num_buff[32];


	testChan1 = tester->GetGParmBool("TestChannel1");
	testChan2 = tester->GetGParmBool("TestChannel2");

	sprintf (buff,"DspHs Filter Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	g_dlogSubTestNum = 0;

	// relay tests begin here
	if (testChan1)
	{
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, AWGHS_FILTER_WIDEBAND);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, AWGHS_FILTER_10MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, AWGHS_FILTER_22MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, DIGHS_FILTER_NONE);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, DIGHS_FILTER_32MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_1, DIGHS_FILTER_65MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	if (testChan2)
	{
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, AWGHS_FILTER_WIDEBAND);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, AWGHS_FILTER_10MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestAwgHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, AWGHS_FILTER_22MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, DIGHS_FILTER_NONE);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, DIGHS_FILTER_32MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsFilter(awgHsSlot, digHsSlot, DSPHS_CHAN_2, DIGHS_FILTER_65MHZ);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DspHs Filter Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DspHs Filter Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header
	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DspHs Filter Test");
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !testFailed;
}


BOOL TestAwgHsFilter (UINT awgHsSlot, UINT digHsSlot, UINT chan, AWGHS_FILTER filter)
{
	bool			testFailed = FALSE;
	char			buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int				i,
					fundBin,
					startAddr,
					numPoints,
					numCycles;
	double			forceVolts;
	double			chLevel = 10.0;
	float			*awgWaveChan,
					*digWaveChan,
					*freqMag,
					fundMag,
					*fundMagArray;
	double			chFreqMhz;
	double			clkFreq;
	double			chFreq,
					fundFreq,
					fourierFreq,
					upperLimit,
					lowerLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			bdRev = board->GetBoardRevShadow();
	BOOL			factoryTestMode;		

	// create dlog test name, comment, and dlog
	factoryTestMode = tester->GetGParmBool("FactoryTestMode");
	switch (chan) {
	case DSPHS_CHAN_1:
		switch (filter) {
		case AWGHS_FILTER_WIDEBAND:
			sprintf (buff,"  AwgHs Ch.1 No Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.1 No Filter Path");
			break;
		case AWGHS_FILTER_10MHZ:
			sprintf (buff,"  AwgHs Ch.1 10MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.1 10MHZ Low Pass Filter Path");
			break;
		case AWGHS_FILTER_22MHZ:
			sprintf (buff,"  AwgHs Ch.1 22MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.1 22MHZ Low Pass Filter Path");
			break;
		}
		break;
	case DSPHS_CHAN_2:
		switch (filter) {
		case AWGHS_FILTER_WIDEBAND:
			sprintf (buff,"  AwgHs Ch.2 No Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.2 No Filter Path");
			break;
		case AWGHS_FILTER_10MHZ:
			sprintf (buff,"  AwgHs Ch.2 10MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.2 10MHZ Low Pass Filter Path");
			break;
		case AWGHS_FILTER_22MHZ:
			sprintf (buff,"  AwgHs Ch.2 22MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  AwgHs Ch.2 22MHZ Low Pass Filter Path");
			break;
		}
		break;
	}

	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// Measure Data
	startAddr = 0x000000;
	numPoints = NUM_DSPHS_POINTS;
	clkFreq = FREQ_SCLK;

	/* Setup AWGHS */
	// Connect AWGHS Channel to System Coax Output
	forceVolts = 0.0;
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, chan, (float) forceVolts);
	awghs->SetGain(awgHsSlot, chan, 0.5f);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, filter);

	// Set Clock
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, clkFreq);
		

	/* Setup DIGHS*/
	// Measure Setup
	dighs->MeasureSetup(digHsSlot,chan,DIGHS_TIME, 0, clkFreq);
		
	// Set Digitizer Clock
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, clkFreq);
			
	// Connect External Input to Channel ADC
	dighs->Connect(digHsSlot, chan, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];
	digWaveChan = new float[numPoints];
	freqMag	 = new float[numPoints/2];
	fundMagArray = new float[NUM_MEAS];
		
	for (i = 0; i < NUM_MEAS; i++) {	
		// Setup Channel Input
		if (filter == AWGHS_FILTER_WIDEBAND) {
			numCycles = BIN_AWGHS_NFILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}
		else if (filter == AWGHS_FILTER_10MHZ) {
			numCycles = BIN_AWGHS_10FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}
		else {
			numCycles = BIN_AWGHS_22FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}

		// Create Waveform		
		CreateSineWave (numPoints, numCycles, awgWaveChan);
		
		// Load Waveform into Memory
		awghs->LoadWaveform (awgHsSlot, chan, startAddr, numPoints, awgWaveChan, NULL);

		// Trigger Waveform
		awghs->Start(awgHsSlot, chan, startAddr, numPoints, 0, AWGHS_TRIGGER_CPU);
		tester->WaitmSec(100);

		// Waveform Measurement
		dighs->Start(digHsSlot, chan, startAddr, numPoints, DIGHS_TRIGGER_CPU, FALSE);

		// Read Waveform Data
		switch (chan) {
		case DSPHS_CHAN_1:
			dighs->ReadWaveform (digHsSlot, chan, startAddr, numPoints, digWaveChan, NULL);
			break;
		case DSPHS_CHAN_2:
			dighs->ReadWaveform (digHsSlot, chan, startAddr, numPoints, NULL, digWaveChan);
			break;
		}

		// Stop AWG
		awghs->Stop(awgHsSlot, chan);

		// Get Mag Array; Determine Fundamental Magnitude
		Magfft (numPoints, digWaveChan, freqMag);
		if (chFreq < (clkFreq/2.0f))
			fundFreq = chFreq;
		else // alias of fundamental
			fundFreq = clkFreq - chFreq;
			
		fourierFreq = clkFreq / (double)(numPoints);
		fundBin = numCycles;
		fundMag = freqMag[fundBin];
		fundMagArray[i] = fundMag;

	}	
	// clean up
	delete [] awgWaveChan;
	delete [] digWaveChan;
	delete [] freqMag;

	// Find max fundamental (should be fundMagArray[0])
	int maxFundIndex = 0;
	for (i = 0; i < NUM_MEAS; i++) {
		if (fundMagArray[i] > fundMagArray[maxFundIndex])
			maxFundIndex = i;
	}
		
	// Recalculate fundMagArray in dBs relative to Max
	float maxFundMag = fundMagArray[maxFundIndex];
	float curFundMag;
	for (i = 0; i < NUM_MEAS; i++) {
		curFundMag = fundMagArray[i];
		fundMagArray[i] = (float) (20.0 * log10((double)curFundMag / (double)maxFundMag));

		// dlog frequency magnitude relative to Max
		switch (filter) {
		case AWGHS_FILTER_WIDEBAND:
			numCycles = BIN_AWGHS_NFILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			upperLimit = 0.0;
			lowerLimit = -3.0;
			break;
		case AWGHS_FILTER_10MHZ:
			numCycles = BIN_AWGHS_10FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			if (chFreq < FILT_10_LO) {
				upperLimit = 0.0;
				lowerLimit = -3.0;
			}
			else if (chFreq > FILT_10_HI) {
				upperLimit = -30.0;
				lowerLimit = -90.0;
			}
			break;
		case AWGHS_FILTER_22MHZ:
			numCycles = BIN_AWGHS_22FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			if (chFreq < FILT_22_LO) {
				upperLimit = 0.0;
				lowerLimit = -3.0;
			}
			else if (chFreq > FILT_22_HI) {
				upperLimit = -30.0;
				lowerLimit = -90.0;
			}
			break;
		}

		chFreqMhz = chFreq / 1e6;
		if (factoryTestMode)
			sprintf(subtest_name_buff,"    %.6fMHz Frequency Test  %f, %f",chFreqMhz, curFundMag, maxFundMag);
		else
			sprintf(subtest_name_buff,"    %.6fMHz Frequency Test",chFreqMhz);

		if (((filter == AWGHS_FILTER_10MHZ) && (chFreq > FILT_10_LO) && (chFreq < FILT_10_HI)) ||
			((filter == AWGHS_FILTER_22MHZ) && (chFreq > FILT_22_LO) && (chFreq < FILT_22_HI)))
			tester->DLog(AUTONUM, subtest_name_buff, fundMagArray[i], U_dB, slot_num_buff);
		else {
			tester->DLog(AUTONUM, subtest_name_buff, fundMagArray[i], lowerLimit, upperLimit, U_dB, slot_num_buff);
			if ((fundMagArray[i] < lowerLimit) || (fundMagArray[i] > upperLimit)) {
				tester->SetFailed();
				testFailed = TRUE;
			}
		}
	}

	delete [] fundMagArray;

	if (testFailed) {
		tester->SetFailed();
		switch (filter) {
		case AWGHS_FILTER_WIDEBAND:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...AwgHs Ch.1 No Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...AwgHs Ch.2 No Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case AWGHS_FILTER_10MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...AwgHs Ch.1 10MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...AwgHs Ch.2 10MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case AWGHS_FILTER_22MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...AwgHs Ch.1 22MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...AwgHs Ch.2 22MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		
		switch (filter) {
		case AWGHS_FILTER_WIDEBAND:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...AwgHs Ch.1 No Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...AwgHs Ch.2 No Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		case AWGHS_FILTER_10MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...AwgHs Ch.1 10MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...AwgHs Ch.2 10MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		case AWGHS_FILTER_22MHZ:
			if (chan == DSPHS_CHAN_1) 
				sprintf (buff,"  ...AwgHs Ch.1 22MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...AwgHs Ch.2 22MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return testFailed;
}


BOOL TestDigHsFilter (UINT awgHsSlot, UINT digHsSlot, UINT chan, DIGHS_FILTER filter)
{
	bool			testFailed = FALSE;
	char			buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int				i,
					fundBin,
					startAddr,
					numPoints,
					numCycles;
	double			forceVolts,
					chLevel = 10.0;
	float			*awgWaveChan,
					*digWaveChan,
					*freqMag,
					fundMag,
					*fundMagArray;
	double			chFreqMhz,
					clkFreq;
	double			chFreq,
					fundFreq,
					fourierFreq,
					upperLimit,
					lowerLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			bdRev = board->GetBoardRevShadow();
		

	// create dlog test name, comment, and dlog
	switch (chan) {
	case DSPHS_CHAN_1:
		switch (filter) {
		case DIGHS_FILTER_NONE:
			sprintf (buff,"  DigHs Ch.1 No Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.1 No Filter Path");
			break;
		case DIGHS_FILTER_32MHZ:
			sprintf (buff,"  DigHs Ch.1 32MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.1 32MHZ Low Pass Filter Path");
			break;
		case DIGHS_FILTER_65MHZ:
			sprintf (buff,"  DigHs Ch.1 65MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.1 65MHZ Low Pass Filter Path");
			break;
		}
		break;
	case DSPHS_CHAN_2:
		switch (filter) {
		case DIGHS_FILTER_NONE:
			sprintf (buff,"  DigHs Ch.2 No Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.2 No Filter Path");
			break;
		case DIGHS_FILTER_32MHZ:
			sprintf (buff,"  DigHs Ch.2 32MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.2 32MHZ Low Pass Filter Path");
			break;
		case DIGHS_FILTER_65MHZ:
			sprintf (buff,"  DigHs Ch.2 65MHZ Low Pass Filter Path Test...");
			sprintf (test_name_buff, "  DigHs Ch.2 65MHZ Low Pass Filter Path");
			break;
		}
		break;
	}

	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// Measure Data
	startAddr = 0x000000;
	numPoints = NUM_DSPHS_POINTS;
	clkFreq = FREQ_SCLK;

	/* Setup AWGHS */
	// Connect AWGHS Channel to System Coax Output
	forceVolts = 0.0f;
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, chan, (float)forceVolts);
	awghs->SetGain(awgHsSlot, chan, 0.5f);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	// Set Clock
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, clkFreq);
		

	/* Setup DIGHS*/
	// Measure Setup
	dighs->MeasureSetup(digHsSlot,chan,DIGHS_TIME, 0, clkFreq);
		
	// Set Digitizer Clock
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, clkFreq);
			
	// Connect External Input to Channel ADC
	dighs->Connect(digHsSlot, chan, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, filter);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];
	digWaveChan = new float[numPoints];
	freqMag	 = new float[numPoints/2];
	fundMagArray = new float[NUM_MEAS];
		
	for (i = 0; i < NUM_MEAS; i++) {	
		// Setup Channel Input
		if (filter == DIGHS_FILTER_NONE) {
			numCycles = BIN_DIGHS_NFILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}
		else if (filter == DIGHS_FILTER_32MHZ) {
			numCycles = BIN_DIGHS_32FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}
		else {
			numCycles = BIN_DIGHS_65FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
		}

		// Create Waveform		
		CreateSineWave (numPoints, numCycles, awgWaveChan);
		
		// Load Waveform into Memory
		awghs->LoadWaveform (awgHsSlot, chan, startAddr, numPoints, awgWaveChan, NULL);

		// Trigger Waveform
		awghs->Start(awgHsSlot, chan, startAddr, numPoints, 0, AWGHS_TRIGGER_CPU);
		tester->WaitmSec(100);

		// Waveform Measurement
		dighs->Start(digHsSlot, chan, startAddr, numPoints, DIGHS_TRIGGER_CPU, FALSE);

		// Read Waveform Data
		switch (chan) {
		case DSPHS_CHAN_1:
			dighs->ReadWaveform (digHsSlot, chan, startAddr, numPoints, digWaveChan, NULL);
			break;
		case DSPHS_CHAN_2:
			dighs->ReadWaveform (digHsSlot, chan, startAddr, numPoints, NULL, digWaveChan);
			break;
		}

		// Stop AWG
		awghs->Stop(awgHsSlot, chan);

		// Get Mag Array; Determine Fundamental Magnitude
		Magfft (numPoints, digWaveChan, freqMag);
		if (chFreq < (clkFreq/2.0f))
			fundFreq = chFreq;
		else // alias of fundamental
			fundFreq = clkFreq - chFreq;
			
		fourierFreq = clkFreq / (double)(numPoints);
		fundBin = numCycles;
		fundMag = freqMag[fundBin];
		fundMagArray[i] = fundMag;

	}	
	// clean up
	delete [] awgWaveChan;
	delete [] digWaveChan;
	delete [] freqMag;

	// Find max fundamental (should be fundMagArray[0])
	int maxFundIndex = 0;
	for (i = 0; i < NUM_MEAS; i++) {
		if (fundMagArray[i] > fundMagArray[maxFundIndex])
			maxFundIndex = i;
	}
		
	// Recalculate fundMagArray in dBs relative to Max
	float maxFundMag = fundMagArray[maxFundIndex];
	float curFundMag;
	for (i = 0; i < NUM_MEAS; i++) {
		curFundMag = fundMagArray[i];
		fundMagArray[i] = (float)(20.0 * log10((double)curFundMag/(double)maxFundMag));

		// dlog frequency magnitude relative to Max
		switch (filter) {
		case DIGHS_FILTER_NONE:
			numCycles = BIN_DIGHS_NFILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			upperLimit = 0.0;
			lowerLimit = -4.0;
			break;
		case DIGHS_FILTER_32MHZ:
			numCycles = BIN_DIGHS_32FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			if (chFreq < FILT_32_LO) {
				upperLimit = 0.0;
				lowerLimit = -4.0;
			}
			else if (chFreq > FILT_32_HI) {
				upperLimit = -30.0;
				lowerLimit = -90.0;
			}
			break;
		case DIGHS_FILTER_65MHZ:
			numCycles = BIN_DIGHS_65FILT[i];
			chFreq = numCycles * clkFreq / (float)(numPoints);
			if (chFreq < FILT_65_LO) {
				upperLimit = 0.0;
				lowerLimit = -3.0;
			}
			else if (chFreq > FILT_65_HI) {
				upperLimit = -30.0;
				lowerLimit = -90.0;
			}
			break;
		}

		chFreqMhz = chFreq / 1e6;
		sprintf(subtest_name_buff,"    %.6fMHz Frequency Test  %f %f",chFreqMhz,curFundMag,maxFundMag);

		if (((filter == DIGHS_FILTER_32MHZ) && (chFreq > FILT_32_LO) && (chFreq < FILT_32_HI)) ||
			((filter == DIGHS_FILTER_65MHZ) && (chFreq > FILT_65_LO) && (chFreq < FILT_65_HI)))
			tester->DLog(AUTONUM, subtest_name_buff, fundMagArray[i], U_dB, slot_num_buff);
		else {
			tester->DLog(AUTONUM, subtest_name_buff, fundMagArray[i], lowerLimit, upperLimit, U_dB, slot_num_buff);
			if ((fundMagArray[i] < lowerLimit) || (fundMagArray[i] > upperLimit)) {
				tester->SetFailed();
				testFailed = TRUE;
			}
		}
	}

	delete [] fundMagArray;

	if (testFailed) {
		tester->SetFailed();
		switch (filter) {
		case DIGHS_FILTER_NONE:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...DigHs Ch.1 No Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...DigHs Ch.2 No Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DIGHS_FILTER_32MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...DigHs Ch.1 32MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...DigHs Ch.2 32MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DIGHS_FILTER_65MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...DigHs Ch.1 65MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			else
				sprintf (buff,"  ...DigHs Ch.2 65MHZ Low Pass Filter Path Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		
		switch (filter) {
		case DIGHS_FILTER_NONE:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...DigHs Ch.1 No Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...DigHs Ch.2 No Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		case DIGHS_FILTER_32MHZ:
			if (chan == DSPHS_CHAN_1)
				sprintf (buff,"  ...DigHs Ch.1 32MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...DigHs Ch.2 32MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		case DIGHS_FILTER_65MHZ:
			if (chan == DSPHS_CHAN_1) 
				sprintf (buff,"  ...DigHs Ch.1 65MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			else 
				sprintf (buff,"  ...DigHs Ch.2 65MHZ Low Pass Filter Path Test in SLOT %d PASSED",digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return testFailed;
}


