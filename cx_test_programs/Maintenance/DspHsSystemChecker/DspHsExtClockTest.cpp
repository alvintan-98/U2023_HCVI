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
const float		FREQ_SCLK   = 30e6;
const int		NUM_CYCLES	= 10909;

void SetupAwgHsClockSource(UINT awgHsClkSlot, UINT chan, float clkFreq);

BOOL ExtClockTest(UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot);
BOOL TestExtClock (UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot, DSPHS_CLKSEL clkSel);

extern "C" TESTAPP_API CCV_STATE DspHsExtClockTest() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	awgHsClkSlot;
	UINT	digHsSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	awgHsClkSlot = GetAwgHsClkSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (awgHsClkSlot > 2) && (awgHsSlot!= awgHsClkSlot) && (digHsSlot > 2) && Initialized())
		SetPassFlag(ExtClockTest(awgHsSlot,awgHsClkSlot, digHsSlot));
	else
		SetPassFlag(FALSE);
}


BOOL ExtClockTest(UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot)
{
	BOOL		testFailed = FALSE;
	char		buff[128],
				test_name_buff[128],
				slot_num_buff[32];

	sprintf (buff,"DspHs External Clock Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	g_dlogSubTestNum = 0;

	// tests begin here
	testFailed = testFailed | TestExtClock(awgHsSlot, awgHsClkSlot, digHsSlot, DSPHS_CLKSEL_EXT_SYS);
	if (testFailed)
	{
		if (tester->GetGParmBool (STOP_ON_ERROR))
			return TEST_FAILED;
	}


	// Only Test DUT Clock/ Reference if in POKY Test System with DspHs Extender Boards
	if (sysType == SYS_POKY) {
		testFailed = testFailed | TestExtClock(awgHsSlot, awgHsClkSlot, digHsSlot, DSPHS_CLKSEL_EXT_DUT);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestExtClock(awgHsSlot, awgHsClkSlot, digHsSlot, DSPHS_CLKSEL_REF_DUT);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}
	else {  // Need Custom Loadboard if tests are to be run on CX or Cobra TestHead
		sprintf (buff,"  Not in POKY Test System; no AWGHS/DIGHS DUT Clock Connection without DspHs Extender Boards");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (buff,"...DspHs External DUT Clock/ DUT Reference Clock Test in SLOTS %d/ %d NOT RUN", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	}


	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DspHs External Clock Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DspHs External Clock Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header
	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DspHs External Clock Test");
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	return !testFailed;
}


BOOL TestExtClock (UINT awgHsSlot, UINT awgHsClkSlot, UINT digHsSlot, DSPHS_CLKSEL clkSel)
{
	bool			testFailed = FALSE;
	char			buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int			    fundBin,
					startAddr,
					numPoints,
					numCycles;
	float			chLevel = 10.0,
					*awgWaveChan,
					*digWaveChan,
					*freqMag,
					*dbcArray,
					fundMag,
					clkFreq;
	double			upperLimit,
					lowerLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			bdRev = board->GetBoardRevShadow(),
					chan = DSPHS_CHAN_1;
	AWGHS_CLKSEL	awgHsClkSel;
	DIGHS_CLKSEL	digHsClkSel;
		

	// create dlog test name, comment, and dlog
	switch (clkSel) {
	case DSPHS_CLKSEL_EXT_SYS:
		sprintf (buff,"  DspHs External System Clock Test...");
		sprintf (test_name_buff, "  DspHs External System Clock Test");
		awgHsClkSel = AWGHS_CLKSEL_EXT_SYS;
		digHsClkSel = DIGHS_CLKSEL_EXT_SYS;
		clkFreq   = FREQ_SCLK;
		break;
	case DSPHS_CLKSEL_EXT_DUT:
		sprintf (buff,"  DspHs External DUT Clock Test...");
		sprintf (test_name_buff, "  DspHs External DUT Clock Test");
		awgHsClkSel = AWGHS_CLKSEL_EXT_DUT;
		digHsClkSel = DIGHS_CLKSEL_EXT_DUT;
		clkFreq   = FREQ_SCLK;
		break;
	case DSPHS_CLKSEL_REF_DUT:
		sprintf (buff,"  DspHs DUT Clock Reference Test...");
		sprintf (test_name_buff, "  DspHs DUT Clock Refence Test");
		awgHsClkSel = AWGHS_CLKSEL_REF_DUT;
		digHsClkSel = DIGHS_CLKSEL_REF_DUT;
		clkFreq   = FREQ_SCLK / 8.0f;
		break;
	}
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// Measure Data
	startAddr = 0x000000;
	numPoints = NUM_DSPHS_POINTS;
	numCycles = NUM_CYCLES;

	// Setup AWGHS Clock Source
	SetupAwgHsClockSource(awgHsClkSlot, AWGHS_CHAN_DUAL, clkFreq);
	tester->WaitmSec(10);

	/* Setup AWGHS */
	// Set Clock
	awghs->SetClock(awgHsSlot, awgHsClkSel, FREQ_SCLK);

	// Connect AWGHS Channel to System Coax Output
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
  	awghs->SetGain(awgHsSlot, chan, 1.0f);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_10MHZ);
	awghs->SetDcOutput(awgHsSlot, chan, 0.0f);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_10MHZ);

	/* Setup DIGHS*/
	DigHsMemInit (digHsSlot, chan, startAddr, numPoints);

	// Measure Setup
	dighs->MeasureSetup(digHsSlot,chan,DIGHS_TIME, 0, FREQ_SCLK);
			
	// Set Digitizer Clock
	dighs->SetClock(digHsSlot, digHsClkSel, FREQ_SCLK);
				
	// Connect External Input to Channel ADC
	dighs->Connect(digHsSlot, chan, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];
	digWaveChan = new float[numPoints];
	freqMag	 = new float[numPoints/2];
	dbcArray = new float[numPoints/2];
			
	// Create Waveform		
	CreateSineWave (numPoints, numCycles, awgWaveChan);
			
	// Load Waveform into Memory
	awghs->LoadWaveform (awgHsSlot, chan, startAddr, numPoints, awgWaveChan, NULL);

	// Trigger Waveform
	awghs->Start(awgHsSlot, chan, startAddr, numPoints, 0, AWGHS_TRIGGER_CPU);
	tester->WaitmSec(10);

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

	int start=0;
	float window[2048];
	
	for (int i=0;i<2048;i++)
		window[i] = digWaveChan[i+start];

	// Get Mag Array; Determine Fundamental Magnitude
	Magfft (numPoints, digWaveChan, freqMag);
	fundBin = numCycles;
	fundMag = freqMag[fundBin];
	LogdBc (numPoints, numCycles, digWaveChan, dbcArray);

	upperLimit = 0.95f;
	lowerLimit = 0.75f;
	if ((fundMag < lowerLimit) || (fundMag > upperLimit))
		testFailed = TRUE;
	sprintf( subtest_name_buff, "    Digitized Waveform Fundamental Magnitude");
	tester->DLog(AUTONUM, subtest_name_buff, fundMag, lowerLimit, upperLimit, U_Vpk, slot_num_buff);

	// Disconnect AWGHS
	awghs->Stop(awgHsSlot, chan);
	awghs->SetFilter(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,AWGHS_CHAN_DUAL);
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);

	// Disconnect DIGHS
	dighs->Start(digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, TRUE);
	dighs->Disconnect(digHsSlot, DIGHS_CHAN_DUAL);

	// Set Clocks Back To Internal, DDS Reference
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, FREQ_SCLK);
	
	if (testFailed) {
		tester->SetFailed();
		switch (clkSel) {
		case DSPHS_CLKSEL_EXT_SYS:
			sprintf (buff,"  ...DspHs External System Clock Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CLKSEL_EXT_DUT:
			sprintf (buff,"  ...DspHs External DUT Clock Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CLKSEL_REF_DUT:
			sprintf (buff,"  ...DspHs DUT Clock Refence Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		switch (clkSel) {
		case DSPHS_CLKSEL_EXT_SYS:
			sprintf (buff,"  ...DspHs External System Clock Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CLKSEL_EXT_DUT:
			sprintf (buff,"  ...DspHs External DUT Clock Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CLKSEL_REF_DUT:
			sprintf (buff,"  ...DspHs DUT Clock Refence Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// clean up
	delete [] awgWaveChan;
	delete [] digWaveChan;
	delete [] freqMag;
	delete [] dbcArray;

	return testFailed;
}


