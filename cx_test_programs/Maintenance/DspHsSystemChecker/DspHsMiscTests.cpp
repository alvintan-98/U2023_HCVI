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
const float		FREQ_SCLK   = 125e6;
const double	GATE_TIME	= 0.01;
const int		NUM_MEAS    = 5;
const int		NUM_CYCLES[NUM_MEAS] = {
					 541,	//  1.03187561 MHz
					4201,	//  8.01277161 MHz
					8389,	// 16.00074768 MHz
				   12589,	// 24.01161194 MHz
				   16787	// 32.01866150 MHz
				};


BOOL MiscellaneousTests(UINT awgHsSlot, UINT digHsSlot, UINT dpcSlot);
BOOL TestDigHsTmuConnect(UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT dpcSlot, BOOL factoryTestMode);
BOOL TestDigHsTmuDisconnect(UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT dpcSlot, BOOL factoryTestMode);

void MapPins (UINT dpcSlot);

extern "C" TESTAPP_API CCV_STATE DspHsMiscTests() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	digHsSlot;
	UINT	dpcSlot;
	UINT    dsqSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	dpcSlot	  = GetDpcSlotNumber();
	dsqSlot   = GetDsqSlotNumber();

	if ((awgHsSlot > 2) && (digHsSlot > 2) && (dpcSlot > 2) && (dsqSlot > 2) && Initialized())
		SetPassFlag(MiscellaneousTests(awgHsSlot,digHsSlot,dpcSlot));
	else
		SetPassFlag(FALSE);
}


BOOL MiscellaneousTests(UINT awgHsSlot, UINT digHsSlot, UINT dpcSlot)
{
	BOOL		testFailed = FALSE,
				testChan1,
				testChan2,
				factoryTestMode;
	char		buff[128],
				test_name_buff[128],
				slot_num_buff[32];

	testChan1 = tester->GetGParmBool("TestChannel1");
	testChan2 = tester->GetGParmBool("TestChannel2");
	factoryTestMode = tester->GetGParmBool("FactoryTestMode");

	// create trace message header
	sprintf (buff,"DspHs Miscellaneous Tests ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// testing begins here
	if (testChan1) {
		testFailed = testFailed | TestDigHsTmuConnect(awgHsSlot, digHsSlot, DSPHS_CHAN_1, dpcSlot, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsTmuDisconnect(awgHsSlot, digHsSlot, DSPHS_CHAN_1, dpcSlot, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}
	if (testChan2) {
		testFailed = testFailed | TestDigHsTmuConnect(awgHsSlot, digHsSlot, DSPHS_CHAN_2, dpcSlot, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
		testFailed = testFailed | TestDigHsTmuDisconnect(awgHsSlot, digHsSlot, DSPHS_CHAN_2, dpcSlot, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DspHs Miscellaneous Tests in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DspHs Miscellaneous Tests in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header
	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DspHs Miscellaneous Tests");
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	return !testFailed;
}


BOOL TestDigHsTmuConnect (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT dpcSlot, BOOL factoryTestMode)
{
	BOOL			testFailed = FALSE;
	char			buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int			    fundBin,
					startAddr,
					numPoints,
					numCycles,
					awgHsToneMHz;
	double			awgHsGain;
	float			*awgWaveChan,
					*digWaveChan,
					*freqMag,
					*dbcArray;
//	float			*dbmArray,
	double			fundMag;
	double			upperLimit,
					lowerLimit,
					awgHsTone,
					result,
					tmuError;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			awgHsChan,
					bdRev = board->GetBoardRevShadow();
		
	awgHsGain = tester->GetParmFloat("AwgHsSourceVoltsPeak");

	// create dlog test name, comment, and dlog
	switch (chan) {
	case DSPHS_CHAN_1: 
		sprintf (buff,"  DigHs CH.1 TMU Connect Test...");
		sprintf (test_name_buff, "  DigHs CH.1 TMU Connect Test");
		break;
	case DSPHS_CHAN_2: 
		sprintf (buff,"  DigHs CH.2 TMU Connect Test...");
		sprintf (test_name_buff, "  DigHs CH.2 TMU Connect Test");
		break;
	}
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// Map Dpc Pins
	MapPins (dpcSlot);

	// Disable Master Clock
	ddp->MasterClock(DDP_DISABLE_CLOCK, 0);
	
	// Measure Data
	startAddr = 0x000000;
	numPoints = NUM_DSPHS_POINTS;

	/* Setup AWGHS */
	// Set Clock
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);

	// Connect AWGHS Channel to System Coax Output
//	awgHsChan = AWGHS_CHAN_1;
	awgHsChan = chan;
	awghs->SetOffsetReference (awgHsSlot, awgHsChan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, awgHsChan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, awgHsChan, AWGHS_FILTER_10MHZ);
	awghs->SetDcOutput(awgHsSlot, awgHsChan, 0.0f);
	awghs->SetGain(awgHsSlot, awgHsChan, (float)awgHsGain);
	awghs->Connect (awgHsSlot, awgHsChan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);
//	awghs->Connect (awgHsSlot, awgHsChan, AWGHS_CONN_DUT_SE_P_A, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	/* Setup DIGHS*/
	DigHsMemInit (digHsSlot, chan, startAddr, numPoints);

	// Measure Setup
	dighs->MeasureSetup(digHsSlot,chan,DIGHS_TIME, 0, FREQ_SCLK);
			
	// Set Digitizer Clock
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, FREQ_SCLK);
				
	// Connect External Input to Channel ADC
	dighs->Connect(digHsSlot, chan, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);
//	dighs->Connect(digHsSlot, chan, DIGHS_CONN_DUT_SE_P_A, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];
	digWaveChan = new float[numPoints];
	freqMag	 = new float[numPoints/2];
	dbcArray = new float[numPoints/2];
			
	for (int i = 0; i < NUM_MEAS; i++) {
		numCycles = NUM_CYCLES[i];
		// Disconnect DigHs From TMU Bus
		dighs->TmuDisconnect(digHsSlot);

		// Create Waveform		
		CreateSineWave (numPoints, numCycles, awgWaveChan);
				
		// Load Waveform into Memory
		awghs->LoadWaveform (awgHsSlot, awgHsChan, startAddr, numPoints, awgWaveChan, NULL);

		// Trigger Waveform
		awghs->Start(awgHsSlot, awgHsChan, startAddr, numPoints, 0, AWGHS_TRIGGER_CPU);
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
		
		// Get Mag Array; Determine Fundamental Magnitude
		Magfft (numPoints, digWaveChan, freqMag);
		fundBin = numCycles;
		fundMag = freqMag[fundBin];
//		LogdBm (numPoints, digWaveChan,dbmArray);
		LogdBc (numPoints, numCycles, digWaveChan, dbcArray);

		upperLimit = 1.25f * awgHsGain;
		lowerLimit = 0.75f * awgHsGain;
		if ((fundMag < lowerLimit) || (fundMag > upperLimit)) { // Fundamental NOT FOUND
			testFailed = TRUE;
			tester->SetFailed();
			sprintf( subtest_name_buff, "    AwgHs Output Signal Not Found By Digitizer");
			tester->DLog(AUTONUM, subtest_name_buff, slot_num_buff);
		}
		else {  // Fundamental FOUND - Do TMU Measurement
			dighs->TmuDisconnect(digHsSlot);
			dighs->TmuConnect(digHsSlot,chan);
			ddp->TMUResetTMU ();
			tester->WaitmSec(100);
			
			awgHsTone = numCycles * FREQ_SCLK / (float)(numPoints);
			ddp->TMUFrequency  (DDP_TMU_PROG_ARM, "1", DDP_TMU_RISING, GATE_TIME, 
								DDP_TMU_COMP_HIGH, awgHsTone, FALSE, TRUE); 
			ddp->TMUMeasure (&result, 10.0); 
			tmuError = awgHsTone * (((0.004f / GATE_TIME) + 1.0f) / (1.0e6));
			tmuError = factoryTestMode ? tmuError : (tmuError * 2.0f);
					
			upperLimit = awgHsTone + tmuError;
			lowerLimit = awgHsTone - tmuError;
			if ((result < lowerLimit) || (result > upperLimit))
				testFailed = TRUE;
			awgHsToneMHz = (int)(awgHsTone / 1e6);
			sprintf(subtest_name_buff, "    TMU %d MHz Frequency Measurement",awgHsToneMHz);
			tester->DLog(AUTONUM, subtest_name_buff, result, lowerLimit, upperLimit, U_MHz, slot_num_buff);
		}

		// Stop AWGHS
 		awghs->Stop(awgHsSlot, awgHsChan);
	}

	// Disconnect AWGHS
	awghs->SetFilter(awgHsSlot,awgHsChan,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,awgHsChan,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,awgHsChan);
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);

	// Disconnect DIGHS
	dighs->Start(digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, TRUE);
	dighs->Disconnect(digHsSlot, DIGHS_CHAN_DUAL);

	if (testFailed) {
		tester->SetFailed();
		switch (chan) {
		case DSPHS_CHAN_1:
			sprintf (buff,"  ...DigHs CH.1 TMU Connect Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CHAN_2:
			sprintf (buff,"  ...DigHs CH.2 TMU Connect Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		switch (chan) {
		case DSPHS_CHAN_1:
			sprintf (buff,"  ...DigHs CH.1 TMU Connect Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CHAN_2:
			sprintf (buff,"  ...DigHs CH.2 TMU Connect Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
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


BOOL TestDigHsTmuDisconnect (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT dpcSlot, BOOL factoryTestMode)
{
	BOOL			testFailed = FALSE;
	char			buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int			    fundBin,
					startAddr,
					numPoints,
					numCycles;
	float			awgHsGain = 0.4f,
					*awgWaveChan,
					*digWaveChan,
					*freqMag,
					*dbcArray,
					fundMag;
	double			upperLimit,
					lowerLimit,
					awgHsTone,
					result,
					tmuError;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			bdRev = board->GetBoardRevShadow();
		

	// create dlog test name, comment, and dlog
	switch (chan) {
	case DSPHS_CHAN_1: 
		sprintf (buff,"  DigHs CH.1 TMU Disconnect Test...");
		sprintf (test_name_buff, "  DigHs CH.1 TMU Disconnect Test");
		break;
	case DSPHS_CHAN_2: 
		sprintf (buff,"  DigHs CH.2 TMU Disconnect Test...");
		sprintf (test_name_buff, "  DigHs CH.2 TMU Disconnect Test");
		break;
	}
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// Map Dpc Pins
	MapPins (dpcSlot);
	
	// Measure Data
	startAddr = 0x000000;
	numPoints = NUM_DSPHS_POINTS;

	/* Setup AWGHS */
	// Set Clock
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);

	// Connect AWGHS Channel to System Coax Output
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_10MHZ);
	awghs->SetDcOutput(awgHsSlot, chan, 0.0f);
	awghs->SetGain(awgHsSlot, chan, awgHsGain);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	/* Setup DIGHS*/
	DigHsMemInit (digHsSlot, chan, startAddr, numPoints);

	// Measure Setup
	dighs->MeasureSetup(digHsSlot,chan,DIGHS_TIME, 0, FREQ_SCLK);
			
	// Set Digitizer Clock
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, FREQ_SCLK);
				
	// Connect External Input to Channel ADC
	dighs->Connect(digHsSlot, chan, DIGHS_CONN_COAX, DIGHS_RANGE_MAX_V, DIGHS_FILTER_65MHZ);

	// Allocate Data Array Memory
	awgWaveChan = new float[numPoints];
	digWaveChan = new float[numPoints];
	freqMag	 = new float[numPoints/2];
	dbcArray = new float[numPoints/2];
			
	int i = 0;
	numCycles = NUM_CYCLES[i];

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
		
	// Get Mag Array; Determine Fundamental Magnitude
	Magfft (numPoints, digWaveChan, freqMag);
	fundBin = numCycles;
	fundMag = freqMag[fundBin];
	LogdBc (numPoints, numCycles, digWaveChan, dbcArray);

	upperLimit = 1.25f * awgHsGain;
	lowerLimit = 0.75f * awgHsGain;
	if ((fundMag < lowerLimit) || (fundMag > upperLimit)) { // Fundamental NOT FOUND
		testFailed = TRUE;
		tester->SetFailed();
		sprintf( subtest_name_buff, "  AwgHs Output Signal Not Found By Digitizer");
		tester->DLog(AUTONUM, subtest_name_buff, slot_num_buff);
	}
	else {  // Fundamental FOUND - Do TMU Measurement (without being connected to TMU Bus)
		dighs->TmuDisconnect(digHsSlot);
		ddp->TMUResetTMU ();
		tester->WaitmSec(100);
		
		awgHsTone = numCycles * FREQ_SCLK / (float)(numPoints);
		ddp->TMUFrequency  (DDP_TMU_PROG_ARM, "1", DDP_TMU_RISING, GATE_TIME, 
							DDP_TMU_COMP_HIGH, awgHsTone, FALSE, TRUE); 
		ddp->TMUMeasure (&result, 10.0); 
		tmuError = awgHsTone * (((0.004f / GATE_TIME) + 1.0f) / (1.0e6));
		tmuError = factoryTestMode ? tmuError : (tmuError * 2.0f);

		if (result != 0) 
			testFailed = TRUE;
	}

	// Stop AWGHS
	awghs->Stop(awgHsSlot, chan);

	// Disconnect AWGHS
	awghs->SetFilter(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,AWGHS_CHAN_DUAL,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,AWGHS_CHAN_DUAL);
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, FREQ_SCLK);

	// Disconnect DIGHS
	dighs->Start(digHsSlot, DIGHS_CHAN_DUAL, startAddr, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, TRUE);
	dighs->Disconnect(digHsSlot, DIGHS_CHAN_DUAL);

	if (testFailed) {
		tester->SetFailed();
		switch (chan) {
		case DSPHS_CHAN_1:
			sprintf (buff,"  ...DigHs CH.1 TMU Disconnect Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CHAN_2:
			sprintf (buff,"  ...DigHs CH.2 TMU Disconnect Test in SLOTS %d/ %d FAILED",awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		switch (chan) {
		case DSPHS_CHAN_1:
			sprintf (buff,"  ...DigHs CH.1 TMU Disconnect Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
			break;
		case DSPHS_CHAN_2:
			sprintf (buff,"  ...DigHs CH.2 TMU Disconnect Test in SLOTS %d/ %d PASSED",awgHsSlot, digHsSlot);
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



void MapPins (UINT dpcSlot) {
	int		unit, 
			pin;

	// Map DPC pins
	ddp->GetUnitMap(1, dpcSlot, &unit);
	if ( unit > 0 )
		ddp->UnMapPinCard(1, unit);
	ddp->MapPinCard(1, dpcSlot);
    for (int i = 1; i <= NUM_PINS_PER_BOARD;i ++) {
		ddp->DutPin(1,dpcSlot,i, &pin);
		if ( pin > 0 )
			ddp->UnMapDutPin(1, pin);
        ddp->MapDUTPin (i, dpcSlot, i);
	}
}
