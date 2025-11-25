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

BOOL DutConnectTest(UINT awgHsSlot, UINT digHsSlot);
BOOL TestDutIOConnects (UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode);
BOOL TestDutORefConnects (UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode);
BOOL TestDutMarkerBit (UINT awgHsSlot, UINT digHsSlot, UINT chan);
BOOL testDutIOConnection (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT connType, BOOL factoryTestMode);
BOOL testDutOffsetRef (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT refType, BOOL factoryTestMode);


extern "C" TESTAPP_API CCV_STATE DspHsDutConnectTest() 
{   //Test Program Start 
    // Start writing your test program here.
	UINT	awgHsSlot;
	UINT	digHsSlot;

	awgHsSlot = GetAwgHsSlotNumber();
	digHsSlot = GetDigHsSlotNumber();
	if ((awgHsSlot > 2) && (digHsSlot > 2) && Initialized())
		SetPassFlag(DutConnectTest(awgHsSlot,digHsSlot));
	else
		SetPassFlag(FALSE);
}


BOOL DutConnectTest(UINT awgHsSlot, UINT digHsSlot)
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

	sprintf (buff,"DspHs Dut Connect Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	g_dlogSubTestNum = 0;

	// relay tests begin here
	if (sysType == SYS_POKY) {
		if (testChan1)
		{
 			testFailed = testFailed | TestDutIOConnects(awgHsSlot, digHsSlot, DSPHS_CHAN_1, factoryTestMode);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
			testFailed = testFailed | TestDutORefConnects(awgHsSlot, digHsSlot, DSPHS_CHAN_1, factoryTestMode);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
			testFailed = testFailed | TestDutMarkerBit(awgHsSlot, digHsSlot, DSPHS_CHAN_1);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
		}

		if (testChan2)
		{
			testFailed = testFailed | TestDutIOConnects(awgHsSlot, digHsSlot, DSPHS_CHAN_2, factoryTestMode);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
			testFailed = testFailed | TestDutORefConnects(awgHsSlot, digHsSlot, DSPHS_CHAN_2, factoryTestMode);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
			testFailed = testFailed | TestDutMarkerBit(awgHsSlot, digHsSlot, DSPHS_CHAN_2);
			if (testFailed)
			{
				if (tester->GetGParmBool (STOP_ON_ERROR))
					return TEST_FAILED;
			}
		}

		// clean up
		if (testFailed) {
			tester->SetFailed();
			sprintf (buff,"...DspHs DUT Connect Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if testFailed
		else {
			sprintf (buff,"...DspHs DUT Connect Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else testFailed

		// DLOG Header
		// create trace/dlog test name, comment
		sprintf (test_name_buff, "DspHs DUT Connect Test");
		sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	}
	else {  // Need Custom Loadboard if tests are to be run on CX or Cobra TestHead
		sprintf (buff,"  Not in POKY Test System; no AWGHS/DIGHS DUT I/O Connection without DspHs Extender Boards");
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (buff,"...DspHs DUT Connect Test in SLOTS %d/ %d NOT RUN", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	}


	return !testFailed;
}


// Test DUT IO Connections
BOOL TestDutIOConnects (UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode)
{
	BOOL			testFailed = FALSE;
	char			buff[128],
					test_name_buff[128],
					slot_num_buff[32];
    
	// Per chan setup
	switch (chan) {
		case DSPHS_CHAN_1: {
			sprintf (buff,"  DspHs CH.1 DUT IO Connect Relay Test...");
			sprintf (test_name_buff, "  DspHs CH.1 DUT IO Connect Relay Test");
			break;
		}
		case DSPHS_CHAN_2: {
			sprintf (buff,"  DspHs CH.2 DUT IO Connect Relay Test...");
			sprintf (test_name_buff, "  DspHs CH.2 DUT IO Connect Relay Test");
			break;
		}
    }

	// Initial Trace/ DLOG Header
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);

	// Test DUT IO Connections
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_SE_P_A, factoryTestMode);
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_SE_N_A, factoryTestMode);
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_DIFF_A, factoryTestMode);
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_SE_P_B, factoryTestMode);
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_SE_N_B, factoryTestMode);
	testFailed = testFailed | testDutIOConnection(awgHsSlot, digHsSlot, chan, CONN_DUT_DIFF_B, factoryTestMode);
	
	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"  ...DspHs DUT IO Connect Relay Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"  ...DspHs DUT IO Connect Relay Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);
	g_dlogSubTestNum = g_dlogSubTestNum + 10;

	return testFailed;
}


// Test DUT Offset Reference Connection
BOOL TestDutORefConnects (UINT awgHsSlot, UINT digHsSlot, UINT chan, BOOL factoryTestMode)
{
	BOOL			testFailed = FALSE;
	char			buff[128],
					test_name_buff[128],
					slot_num_buff[32];
    
	// Per chan setup
	switch (chan) {
		case DSPHS_CHAN_1: {
			sprintf (buff,"  DspHs CH.1 DUT Offset Reference Relay Test...");
			sprintf (test_name_buff, "  DspHs CH.1 DUT Offset Reference Relay Test");
			break;
		}
		case DSPHS_CHAN_2: {
			sprintf (buff,"  DspHs CH.2 DUT Offset Reference Relay Test...");
			sprintf (test_name_buff, "  DspHs CH.2 DUT Offset Reference Relay Test");
			break;
		}
    }

	// Initial Trace/ DLOG Header
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);

	// Test DUT IO Connections
	testFailed = testFailed | testDutOffsetRef(awgHsSlot, digHsSlot, chan, OFF_REF_DUT_A, factoryTestMode);
	testFailed = testFailed | testDutOffsetRef(awgHsSlot, digHsSlot, chan, OFF_REF_DUT_B, factoryTestMode);
	
	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"  ...DspHs DUT Offset Reference Relay Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"  ...DspHs DUT Offset Reference Relay Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);
	g_dlogSubTestNum = g_dlogSubTestNum + 10;

	return testFailed;
}


// Test DUT IO Connections
BOOL TestDutMarkerBit (UINT awgHsSlot, UINT digHsSlot, UINT chan)
{
	BOOL			testFailed = FALSE;
	char			buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	ULONG			address,
					numPoints;
	unsigned short	*awgMkrArray,
					*digMkrArray;
    
	// Per chan setup
	switch (chan) {
		case DSPHS_CHAN_1: {
			sprintf (buff,"  DspHs CH.1 DUT Marker Bit Test...");
			sprintf (test_name_buff, "  DspHs CH.1 DUT Marker Bit Test");
			break;
		}
		case DSPHS_CHAN_2: {
			sprintf (buff,"  DspHs CH.2 DUT Marker Bit Test...");
			sprintf (test_name_buff, "  DspHs CH.2 DUT Marker Bit Test");
			break;
		}
    }

	// Initial Trace/ DLOG Header
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);
//	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);

	/************************/
	/* Test DUT Marker Bits */
	/************************/
	// Setup
	awghs->SetClock(awgHsSlot, AWGHS_CLKSEL_REF_DDS, 125e6);
	dighs->SetClock(digHsSlot, DIGHS_CLKSEL_REF_DDS, 125e6);
	address = 0x000000;
	numPoints = 1;

	// Create/ Load Single Point Marker Bit Array
	// -set Marker Bit Output to 0
	awgMkrArray = new unsigned short [numPoints];
	awgMkrArray[0] = 0;

	if (chan == DSPHS_CHAN_1)
		awghs->LoadMarker (awgHsSlot, chan, address, numPoints, awgMkrArray, NULL);
	else
		awghs->LoadMarker (awgHsSlot, chan, address, numPoints, NULL, awgMkrArray);

	// Enable AWGHS and DIGHS Marker Bits
	awghs->EnableMarker	(awgHsSlot, chan);
	dighs->EnableMarker	(digHsSlot, chan);
	
	// Start AWGHS - loop infinite
	awghs->Start (awgHsSlot, chan, address, numPoints, 0, AWGHS_TRIGGER_CPU);
	tester->WaitmSec(10);

	// Start DIGHS
	dighs->Start (digHsSlot, chan, address, numPoints, DIGHS_TRIGGER_CPU, FALSE);
	tester->WaitmSec(10);

	// Stop AWGHS
	awghs->Stop (awgHsSlot, chan);

	// Read Back Marker Bit Data from DIGHS
	digMkrArray = new unsigned short [numPoints];
	dighs->ReadMarker (digHsSlot, chan, address, numPoints, digMkrArray);

	// Check if DIGHS/AWGHS Marker Data Match
	if (digMkrArray[0] != awgMkrArray[0])
		testFailed = TRUE;
	

	// Load Single Point Marker Bit Array
	// -set Marker Bit Output to 0
	awgMkrArray[0] = 1;

	if (chan == DSPHS_CHAN_1)
		awghs->LoadMarker (awgHsSlot, chan, address, numPoints, awgMkrArray, NULL);
	else
		awghs->LoadMarker (awgHsSlot, chan, address, numPoints, NULL, awgMkrArray);

	// Start AWGHS - loop infinite
	awghs->Start (awgHsSlot, chan, address, numPoints, 0, AWGHS_TRIGGER_CPU);
	tester->WaitmSec(10);

	// Start DIGHS - loop infinite
	dighs->Start (digHsSlot, chan, address, numPoints, DIGHS_TRIGGER_CPU, FALSE);
	tester->WaitmSec(10);

	// Stop AWGHS
	awghs->Stop (awgHsSlot, chan);

	// Read Back Marker Bit Data From DIGHS
	dighs->ReadMarker (digHsSlot, chan, address, numPoints, digMkrArray);

	// Check if DIGHS/AWGHS Marker Data Match
	if (digMkrArray[0] != awgMkrArray[0])
		testFailed = TRUE;

	// Disable AWGHS/ DIGHS Markers
	awghs->DisableMarker (awgHsSlot, chan);
	dighs->DisableMarker (digHsSlot, chan);

	delete [] awgMkrArray;
	delete [] digMkrArray;

	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"  ...DspHs DUT Marker Bit Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"  ...DspHs DUT Marker Bit Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);
	g_dlogSubTestNum = g_dlogSubTestNum + 10;

	return testFailed;
}


BOOL testDutIOConnection (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT connType, BOOL factoryTestMode)
{
	const float		REV1_TEST_MARGIN = 0.20f;
	const float		REV2p_TEST_MARGIN = 0.125f;
	const int		NUM_DSPHS_POINTS = 100;
	BOOL			testFailed = FALSE;
	char			test_name_buff[128],
					slot_num_buff[32];
	float			forceVolts,
					expectVolts,
					*waveChan,
					result,
					margin,
					lowerLimit,
					upperLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			digHsBdRev = board->GetBoardRevShadow();
	AWGHS_CONN_TYPE awghsConn;
	DIGHS_CONN_TYPE	dighsConn;

	forceVolts = 0.5f;
    
	// Per chan setup
	switch (chan) {
		case DSPHS_CHAN_1:
			// Per connType setup
			switch (connType) {
				case CONN_DUT_SE_P_A:
					awghsConn = AWGHS_CONN_DUT_SE_P_A;
					dighsConn = DIGHS_CONN_DUT_SE_P_A;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.1-A DUT Single Ended Positive Connect Relay Test");
					break;
				case CONN_DUT_SE_N_A:
					awghsConn = AWGHS_CONN_DUT_SE_N_A;
					dighsConn = DIGHS_CONN_DUT_SE_N_A;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.1-A DUT Single Ended Negative Connect Relay Test");
					break;
				case CONN_DUT_DIFF_A: 
					awghsConn = AWGHS_CONN_DUT_DIFF_A;
					dighsConn = DIGHS_CONN_DUT_DIFF_A;
					expectVolts = forceVolts + 0.05f;  // Add slight offset for diff connect
					forceVolts = forceVolts / 2.0f;
					sprintf (test_name_buff, "    DspHs CH.1-A DUT Differential Connect Relay Test");
					break;
				case CONN_DUT_SE_P_B: 
					awghsConn = AWGHS_CONN_DUT_SE_P_B;
					dighsConn = DIGHS_CONN_DUT_SE_P_B;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.1-B DUT Single Ended Positive Connect Relay Test");
					break;
				case CONN_DUT_SE_N_B:
					awghsConn = AWGHS_CONN_DUT_SE_N_B;
					dighsConn = DIGHS_CONN_DUT_SE_N_B;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.1-B DUT Single Ended Negative Connect Relay Test");
					break;
				case CONN_DUT_DIFF_B:
					awghsConn = AWGHS_CONN_DUT_DIFF_B;
					dighsConn = DIGHS_CONN_DUT_DIFF_B;
					expectVolts = forceVolts + 0.05f;  // Add slight offset for diff connect
					forceVolts = forceVolts / 2.0f;
					sprintf (test_name_buff, "    DspHs CH.1-B DUT Differential Connect Relay Test");
					break;
			}
			break;
		case DSPHS_CHAN_2:
			switch (connType) { 
				case CONN_DUT_SE_P_A:
					awghsConn = AWGHS_CONN_DUT_SE_P_A;
					dighsConn = DIGHS_CONN_DUT_SE_P_A;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.2-A DUT Single Ended Positive Connect Relay Test");
					break;
				case CONN_DUT_SE_N_A: 
					awghsConn = AWGHS_CONN_DUT_SE_N_A;
					dighsConn = DIGHS_CONN_DUT_SE_N_A;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.2-A DUT Single Ended Negative Connect Relay Test");
					break;
				case CONN_DUT_DIFF_A:
					awghsConn = AWGHS_CONN_DUT_DIFF_A;
					dighsConn = DIGHS_CONN_DUT_DIFF_A;
					expectVolts = forceVolts + 0.05f;  // Add slight offset for diff connect
					forceVolts = forceVolts / 2.0f;
					sprintf (test_name_buff, "    DspHs CH.2-A DUT Differential Connect Relay Test");
					break;
				case CONN_DUT_SE_P_B: 
					awghsConn = AWGHS_CONN_DUT_SE_P_B;
					dighsConn = DIGHS_CONN_DUT_SE_P_B;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.2-B DUT Single Ended Positive Connect Relay Test");
					break;
				case CONN_DUT_SE_N_B:
					awghsConn = AWGHS_CONN_DUT_SE_N_B;
					dighsConn = DIGHS_CONN_DUT_SE_N_B;
					expectVolts = forceVolts;
					sprintf (test_name_buff, "    DspHs CH.2-B DUT Single Ended Negative Connect Relay Test");
					break;
				case CONN_DUT_DIFF_B:
					awghsConn = AWGHS_CONN_DUT_DIFF_B;
					dighsConn = DIGHS_CONN_DUT_DIFF_B;
					expectVolts = forceVolts + 0.05f;  // Add slight offset for diff connect
					forceVolts = forceVolts / 2.0f;
					sprintf (test_name_buff, "    DspHs CH.2-B DUT Differential Connect Relay Test");
					break;
			}
			break;
    }

	// DLOG Slot Number Buffer 
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);

	
	/******************/
	/* Main Test Body */
	/******************/
	// Connect AWGHS Channel to DUT Output
	awghs->SetOffsetReference (awgHsSlot, chan, AWGHS_OFFSET_REF_GND);
	awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
	awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
	awghs->SetDcOutput(awgHsSlot, chan, forceVolts);
	awghs->Connect (awgHsSlot, chan, awghsConn, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

	// Connect DIGHS Channel to DUT IO Input
	dighs->SetOffsetReference(digHsSlot, chan, DIGHS_OFFSET_GND);
	dighs->Connect(digHsSlot, chan, dighsConn, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);	

	tester->WaitmSec(10);


	// Take Measurement
	// Setup to read the incoming signal from the Analog Bus
	waveChan = new float [NUM_DSPHS_POINTS];
	dighs->Start(digHsSlot, chan, 0x0000, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, FALSE);
	if (chan == DSPHS_CHAN_1)
		dighs->ReadWaveform(digHsSlot,chan, 0x0000, NUM_DSPHS_POINTS, waveChan, NULL);
	else
		dighs->ReadWaveform(digHsSlot,chan, 0x0000, NUM_DSPHS_POINTS, NULL, waveChan);


	// Calculate and DLOG Result
	if (digHsBdRev == 1) {
		margin = fabs(expectVolts * (factoryTestMode?REV1_TEST_MARGIN:(REV1_TEST_MARGIN * 2.0f)));
		upperLimit = expectVolts + margin;
		lowerLimit = expectVolts - margin;
	}
	else {
		margin = fabs(expectVolts * (factoryTestMode?REV2p_TEST_MARGIN:(REV2p_TEST_MARGIN * 2.0f)));
		upperLimit = (expectVolts /* * 0.9f */) + margin;
		lowerLimit = (expectVolts /* * 0.9f */) - margin;
	}

	result = GetAvgDCVoltage(NUM_DSPHS_POINTS, waveChan);
	if ((result < lowerLimit) || (result > upperLimit))
		testFailed = true;

	tester->DLog(AUTONUM,test_name_buff, result, lowerLimit, upperLimit, U_V, slot_num_buff);

	// Disconnect DIGHS
	dighs->Disconnect(digHsSlot, chan);

	// Disconnect AWGHS
	awghs->SetFilter(awgHsSlot,chan,AWGHS_FILTER_NONE);
	awghs->SetRange(awgHsSlot,chan,AWGHS_RANGE_NONE);
	awghs->Disconnect(awgHsSlot,chan);

	return testFailed;
}


BOOL testDutOffsetRef (UINT awgHsSlot, UINT digHsSlot, UINT chan, UINT refType, BOOL factoryTestMode)
{
	const float		REV1_TEST_MARGIN = 0.20f;
	const float		REV2p_TEST_MARGIN = 0.125f;
	const int		NUM_DSPHS_POINTS = 100;
	BOOL			testFailed = FALSE;
	char			buff[128],
					test_name_buff[128],
					slot_num_buff[32];
	float			offsetVolts,
					forceVolts,
					expectVolts,
					*waveChan,
					result,
					margin,
					lowerLimit,
					upperLimit;
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsSlot);
	UINT			digHsBdRev = board->GetBoardRevShadow(),
					oviChannel;
	AWGHS_CONN_TYPE awghsConn;
	DIGHS_CONN_TYPE	dighsConn;
	AWGHS_OFFSET_REF  awghsRef;
	DIGHS_OFFSET_TYPE dighsRef = DIGHS_OFFSET_DUT;

	offsetVolts = 2.5f;
	forceVolts  = 0.5f;
    
	// Per chan setup
	switch (chan) {
		case DSPHS_CHAN_1: 
			// Per refType setup
			switch (refType) {
				case OFF_REF_DUT_A:
					awghsConn = AWGHS_CONN_DUT_SE_P_A;
					dighsConn = DIGHS_CONN_DUT_SE_P_A;
					awghsRef = AWGHS_OFFSET_REF_DUT_A;
					sprintf (test_name_buff, "    DspHs CH.1-A DUT Offset Reference Connect Relay Test");
					break;
				case OFF_REF_DUT_B:
					awghsConn = AWGHS_CONN_DUT_SE_P_B;
					dighsConn = DIGHS_CONN_DUT_SE_P_B;
					awghsRef = AWGHS_OFFSET_REF_DUT_B;
					sprintf (test_name_buff, "    DspHs CH.1-B DUT Offset Reference Connect Relay Test");
					break;
			}
			break;
		case DSPHS_CHAN_2:
			// Per refType setup
			switch (refType) { 
				case OFF_REF_DUT_A:
					awghsConn = AWGHS_CONN_DUT_SE_P_A;
					dighsConn = DIGHS_CONN_DUT_SE_P_A;
					awghsRef = AWGHS_OFFSET_REF_DUT_A;
					sprintf (test_name_buff, "    DspHs CH.2-A DUT Offset Reference Connect Relay Test");
					break;
				case OFF_REF_DUT_B:
					awghsConn = AWGHS_CONN_DUT_SE_P_B;
					dighsConn = DIGHS_CONN_DUT_SE_P_B;
					awghsRef = AWGHS_OFFSET_REF_DUT_B;
					sprintf (test_name_buff, "    DspHs CH.2-B DUT Offset Reference Connect Relay Test");
					break;
			}
			break;
    }

	// Initial Trace/ DLOG Header
	sprintf (slot_num_buff, "AWGHS/ DIGHS in SLOTS %d/ %d", awgHsSlot, digHsSlot);

	
	/******************/
	/* Main Test Body */
	/******************/
	if (!(ovi->IsOvi(OVI_SLOT))) {
		sprintf (buff,"  ...ERROR: OVI not detected in slot %d", OVI_SLOT);
		ShowTraceMessage(buff, MESSAGE_TYPE_ERROR);
		testFailed = true;
	}
	else {
		// Initialize OVI
		ovi->BoardInit(OVI_SLOT);
		oviChannel = 1;
		
		// Setup OVI to Force 0 Volts on CH 1  
		ovi->SetVoltage(OVI_SLOT, oviChannel, 0.0,0.025,-0.025,OVI_RANGE_50MA);

		// Gate On OVI
		ovi->GateOn(OVI_SLOT);

		// Connect OVI Channel 1 to CAL_FORCE_HI
		ovi->Connect(OVI_SLOT, oviChannel, OVI_LOCAL);
		ovi->SetRelays(OVI_SLOT, oviChannel, OVI_RELAY_CLOSE, OVI_RELAY_CALIBRATION);

		// Setup OVI to Force Offset Voltage on CH 1
		ovi->SetVoltage(OVI_SLOT, oviChannel, offsetVolts,0.025,-0.025,OVI_RANGE_50MA);

		// Connect AWGHS Channel to DUT Output
		awghs->SetRange(awgHsSlot, chan, AWGHS_RANGE_1V);
		awghs->SetFilter(awgHsSlot, chan, AWGHS_FILTER_WIDEBAND);
		awghs->SetDcOutput(awgHsSlot, chan, forceVolts);
		awghs->SetOffsetReference (awgHsSlot, chan, awghsRef);
		awghs->Connect (awgHsSlot, chan, awghsConn, AWGHS_RANGE_1V, AWGHS_FILTER_WIDEBAND);

		// Connect DIGHS Channel to DUT IO Input
		dighs->Connect(digHsSlot, chan, dighsConn, DIGHS_RANGE_MAX_V, DIGHS_FILTER_NONE);	
		dighs->SetOffsetReference(digHsSlot, chan, dighsRef);

		tester->WaitmSec(10);


		// Take Measurement
		// Setup to read the incoming signal from the Analog Bus
		waveChan = new float [NUM_DSPHS_POINTS];
		dighs->Start(digHsSlot, chan, 0x0000, NUM_DSPHS_POINTS, DIGHS_TRIGGER_CPU, FALSE);
		if (chan == DSPHS_CHAN_1)
			dighs->ReadWaveform(digHsSlot,chan, 0x0000, NUM_DSPHS_POINTS, waveChan, NULL);
		else
			dighs->ReadWaveform(digHsSlot,chan, 0x0000, NUM_DSPHS_POINTS, NULL, waveChan);


		// Calculate and DLOG Result
		expectVolts = forceVolts;
		if (digHsBdRev == 1) {
			margin = fabs(expectVolts * (factoryTestMode?REV1_TEST_MARGIN:(REV1_TEST_MARGIN * 2.0f)));
			upperLimit = expectVolts + margin;
			lowerLimit = expectVolts - margin;
		}
		else {
			margin = fabs(expectVolts * (factoryTestMode?REV2p_TEST_MARGIN:(REV2p_TEST_MARGIN * 2.0f)));
			upperLimit = (expectVolts /* * 0.9f*/) + margin;
			lowerLimit = (expectVolts /* * 0.9f*/) - margin;
		}

		result = GetAvgDCVoltage(NUM_DSPHS_POINTS, waveChan);
		if ((result < lowerLimit) || (result > upperLimit))
			testFailed = true;

		tester->DLog(AUTONUM,test_name_buff, result, lowerLimit, upperLimit, U_V, slot_num_buff);

		// Disconnect DIGHS
		dighs->Disconnect(digHsSlot, chan);

		// Disconnect AWGHS
		awghs->SetFilter(awgHsSlot,chan,AWGHS_FILTER_NONE);
		awghs->SetRange(awgHsSlot,chan,AWGHS_RANGE_NONE);
		awghs->Disconnect(awgHsSlot,chan);
	}

	return testFailed;
}

