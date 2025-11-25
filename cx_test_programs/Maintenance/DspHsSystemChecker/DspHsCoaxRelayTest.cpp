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

// Subtest Function Prototypes
BOOL CoaxRelayTest(UINT awgHsSlot, UINT digHsSlot);
BOOL TestCoaxRelays	(UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode);


extern "C" TESTAPP_API CCV_STATE DspHsCoaxRelayTest() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	digHsSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (digHsSlot > 2) && Initialized())
		SetPassFlag(CoaxRelayTest(awgHsSlot,digHsSlot));
	else 
		SetPassFlag(FALSE);
}


BOOL CoaxRelayTest(UINT awgHsSlot, UINT digHsSlot)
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

	sprintf (buff,"DspHs Relay Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	g_dlogSubTestNum = 0;

	// relay tests begin here
	if (testChan1)
	{
 		testFailed = testFailed | TestCoaxRelays(awgHsSlot, digHsSlot, DSPHS_CHAN_1, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	if (testChan2)
	{
 		testFailed = testFailed | TestCoaxRelays(awgHsSlot, digHsSlot, DSPHS_CHAN_2, factoryTestMode);
		if (testFailed)

		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}


	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DspHs Coax Relay Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DspHs Coax Relay Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header
	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DspHs Coax Relay Test");
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	
	return !testFailed;
}


// Test Coax Select Relays
BOOL TestCoaxRelays (UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode)
{
	const float		REV1_TEST_MARGIN = 0.20f;
	const float		REV2p_TEST_MARGIN = 0.125f;
	const int		NUM_DSPHS_POINTS = 100;
	BOOL			testFailed = FALSE;
	char			buff[128],
					prompt_buff[128],
					subtest_name_buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	int				promptResult;
	float			forceVolts,
					expectVolts,
					*waveChan,
					result,
					margin,
					lowerLimit,
					upperLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			digHsBdRev = board->GetBoardRevShadow();

    switch (chan) {
        case DSPHS_CHAN_1:
			// Print Initial Message
			sprintf (buff,"  DspHs CH.1 Coax Select Relay Test ...");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

			// create dlog test name, comment
			sprintf (test_name_buff, "  DspHs CH.1 Coax Select Relay Test");
            break;
        case DSPHS_CHAN_2:
			// Print Initial Message
			sprintf (buff,"  DspHs CH.2 Coax Select Relay Test ...");
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

			// create dlog test name, comment
			sprintf (test_name_buff, "  DspHs CH.2 Coax Select Relay Test");
            break;
        default:
            break;
    }

	// Initial DLOG Header
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);


	// Main Test Body
	/*****************************************************/
	/* TEST AWGHS System Coax to DIGHS Coax Connect Path */
	/*****************************************************/
	forceVolts = 0.5f;

	// Connect AWGHS Channel to System Coax Output
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, chan, forceVolts);
	awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_SYS, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	// Connect DIGHS Channel to Coax Input 
	dighs->Connect(digHsSlot,chan,DSPHS_CONN_COAX,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);	
	tester->WaitmSec(10);

	// Take Measurement
	// Setup to read the incoming signal from the Analog Bus
	waveChan = new float [NUM_DSPHS_POINTS];
	dighs->Start(digHsSlot, chan, 0x0000, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, FALSE);
	switch (chan) {
	case DSPHS_CHAN_1:
		dighs->ReadWaveform(digHsSlot,chan, 0x0000,NUM_DSPHS_POINTS,waveChan, NULL);
		sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 1 System Coax Connect Relay Test");
		break;
	case DSPHS_CHAN_2:
		dighs->ReadWaveform(digHsSlot,chan, 0x0000,NUM_DSPHS_POINTS, NULL, waveChan);
		sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 2 System Coax Connect Relay Test");
		break;
	}


	// Calculate and DLOG Result
	expectVolts = forceVolts;
	if (digHsBdRev == 1)
		margin = fabs(expectVolts * (factoryTestMode?REV1_TEST_MARGIN:(REV1_TEST_MARGIN * 2.0f)));
	else
		margin = fabs(expectVolts * (factoryTestMode?REV2p_TEST_MARGIN:(REV2p_TEST_MARGIN * 2.0f)));
	upperLimit = (expectVolts) + margin;
	lowerLimit = (expectVolts) - margin;

	result = GetAvgDCVoltage(NUM_DSPHS_POINTS, waveChan);
	if ((result < lowerLimit) || (result > upperLimit))
		testFailed = true;

	tester->DLog(AUTONUM,subtest_name_buff, result, lowerLimit, upperLimit, U_V, slot_num_buff);

		
	// Disconnect AWG
	awghs->SetFilter(awgHsSlot,chan,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,chan,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,chan);


	/***************************************************/
	/* TEST AWGHS User Coax to DIGHS Coax Connect Path */
	/***************************************************/
	// Prompt User To Connect AWGHS User Coax Output To DIGHS Coax Input
	switch (chan) {
	case DSPHS_CHAN_1:
		sprintf(prompt_buff, "Connect AWGHS CH.1 User Coax Output To DIGHS CH.1 Coax Input");
		break;
	case DSPHS_CHAN_2:
		sprintf(prompt_buff, "Connect AWGHS CH.2 User Coax Output To DIGHS CH.2 Coax Input");
		break;
	}
	promptResult = tester->PromptBox(prompt_buff, PB_OKCANCEL);
	
	if (promptResult == PBR_OK) {
		// Connect AWGHS Channel to User Coax Output
		awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
		awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
		awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
		awghs->SetDcOutput(awgHsSlot, chan, forceVolts);
		awghs->Connect (awgHsSlot, chan, AWGHS_CONN_COAX_USR, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

		// Connect DIGHS Channel to Coax Input 
		dighs->Connect(digHsSlot,chan,DSPHS_CONN_COAX,DIGHS_RANGE_MAX_V,DIGHS_FILTER_NONE);	
		tester->WaitmSec(10);

		// Take Measurement
		// Setup to read the incoming signal from the Analog Bus
		waveChan = new float [NUM_DSPHS_POINTS];
		dighs->Start(digHsSlot, chan, 0x0000, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, FALSE);
		switch (chan) {
		case DSPHS_CHAN_1:
			dighs->ReadWaveform(digHsSlot,chan, 0x0000,NUM_DSPHS_POINTS,waveChan, NULL);
			sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 1 User Coax Connect Relay Test");
			break;
		case DSPHS_CHAN_2:
			dighs->ReadWaveform(digHsSlot,chan, 0x0000,NUM_DSPHS_POINTS, NULL, waveChan);
			sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 2 User Coax Connect Relay Test");
			break;
		}

		// Calculate and DLOG Result
		expectVolts = forceVolts;
		if (digHsBdRev == 1)
			margin = fabs(expectVolts * (factoryTestMode?REV1_TEST_MARGIN:(REV1_TEST_MARGIN * 2.0f)));
		else
			margin = fabs(expectVolts * (factoryTestMode?REV2p_TEST_MARGIN:(REV2p_TEST_MARGIN * 2.0f)));
		upperLimit = (expectVolts) + margin;
		lowerLimit = (expectVolts) - margin;

		result = GetAvgDCVoltage(NUM_DSPHS_POINTS, waveChan);
		if ((result < lowerLimit) || (result > upperLimit))
			testFailed = true;

		tester->DLog(AUTONUM,subtest_name_buff, result, lowerLimit, upperLimit, U_V, slot_num_buff);

		
		// Disconnect AWG
		awghs->SetFilter(awgHsSlot,chan,AWGHS_FILTER_NONE);
		awghs->SetRange(awgHsSlot,chan,AWGHS_RANGE_NONE);
		awghs->Disconnect(awgHsSlot,chan);
	}
	else {
		switch (chan) {
		case DSPHS_CHAN_1:
			sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 1 User Coax Connect Relay Test");
			break;
		case DSPHS_CHAN_2:
			sprintf (subtest_name_buff, "    AWGHS to DIGHS Channel 2 User Coax Connect Relay Test");
			break;
		}
		testFailed = TRUE;
		tester->SetFailed();
		tester->DLog(AUTONUM, subtest_name_buff, slot_num_buff);
	}

	// Prompt User to Reconnect AWGHS System Coax Output to DIGHS Coax Input
	switch (chan) {
	case DSPHS_CHAN_1:
		sprintf(prompt_buff, "Connect AWGHS CH.1 System Coax Output To DIGHS CH.1 Coax Input");
		break;
	case DSPHS_CHAN_2:
		sprintf(prompt_buff, "Connect AWGHS CH.2 System Coax Output To DIGHS CH.2 Coax Input");
		break;
	}
	promptResult = tester->PromptBox(prompt_buff, PB_OKCANCEL);
	
	// Clean Up
	if (testFailed) {
		tester->SetFailed();
	    switch (chan) {
        case AWGHS_CHAN_1:
			sprintf (buff,"  ...DspHs CH.1 Coax Relay Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
			break;
        case AWGHS_CHAN_2:
			sprintf (buff,"  ...DspHs CH.2 Coax Relay Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
	    switch (chan) {
        case AWGHS_CHAN_1:
			sprintf (buff,"  ...DspHs CH.1 Coax Relay Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
			break;
        case AWGHS_CHAN_2:
			sprintf (buff,"  ...DspHs CH.2 Coax Relay Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
			break;
		}
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else testFailed

	// create dlog
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	g_dlogSubTestNum += 10;

	return testFailed;
}


