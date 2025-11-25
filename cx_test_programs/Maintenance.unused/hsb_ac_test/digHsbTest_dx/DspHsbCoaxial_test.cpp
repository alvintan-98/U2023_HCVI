// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "DspHsbSystemChecker.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

BOOL CoaxTest(UINT awgHsSlot, UINT digHsbSlot);
BOOL TestCoaxPerform(UINT awgHsSlot, UINT digHsbSlot, UINT chan, BOOL factoryTestMode);
//BOOL TestCoaxConnect(UINT awgHsSlot, UINT digHsbSlot, UINT chan, BOOL factoryTestMode);
BOOL CoaxConnect	(UINT awgHsSlot, UINT digHsbSlot, UINT chan, UINT numPoints,UINT numCycles,				//variable input
					 float clkFreq,	 double chFreq,	  BOOL factoryTestMode);				 

extern "C" TESTAPP_API void DspHsbCoaxial_test() 
{   // 
//{ TestScape Parameters Auto Generated
//} TestScape Parameters

// Start writing your test function here.
	UINT	awgHsSlot  = 7;
	UINT	digHsbSlot = 14;
	CoaxTest(awgHsSlot,digHsbSlot);

}

//===Coaxial connections AC charactirization============== 
BOOL CoaxTest(UINT awgHsSlot, UINT digHsbSlot)
{
	BOOL		testFailed = FALSE,
	    		testChan1,testChan2,
				factoryTestMode;
	char		buff[128],
				test_name_buff[128],
				slot_num_buff[32];

	testChan1 = tester->GetGParmBool("TestChannel1");
	testChan2 = tester->GetGParmBool("TestChannel2");
	factoryTestMode = tester->GetGParmBool("FactoryTestMode");

	sprintf (buff,"DigHsb Coaxial AC charaterization ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	g_dlogSubTestNum = 0;

	// coaxil tests begin here
	if (testChan1)
	{
 		testFailed = testFailed | TestCoaxPerform(awgHsSlot, digHsbSlot, DSPHS_CHAN_1, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	if (testChan2)
	{
 		testFailed = testFailed | TestCoaxPerform(awgHsSlot, digHsbSlot, DSPHS_CHAN_2, factoryTestMode);
		if (testFailed)
		{
			if (tester->GetGParmBool (STOP_ON_ERROR))
				return TEST_FAILED;
		}
	}

	// clean up
	if (testFailed) {
		tester->SetFailed();
		sprintf (buff,"...DigHsb Coax Test in SLOTS %d/ %d FAILED", awgHsSlot, digHsbSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if testFailed
	else {
		sprintf (buff,"...DigHsb Coax Test in SLOTS %d/ %d PASSED", awgHsSlot, digHsbSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else testFailed

	// DLOG Header 	// create trace/dlog test name, comment
	sprintf (test_name_buff, "DigHsb Coax Relay Test");
	sprintf (slot_num_buff, "AWGHS/ DIGHSB in SLOTS %d/ %d", awgHsSlot, digHsbSlot);
	tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
 
 return !testFailed;
}

BOOL TestCoaxPerform (UINT awgHsSlot, UINT digHsbSlot, UINT chan, BOOL factoryTestMode)
{
	const float		REV1_TEST_MARGIN = 0.20f;
	const float		REV2p_TEST_MARGIN = 0.125f;
	const int		NUM_DSPHS_POINTS = 100;
	BOOL			testFailed = FALSE;
	char			buff[128],
					test_name_buff[128],			
					subtest_name_buff[128],
					
					slot_num_buff[32];
											
	
	StiDigHsBoard	*board = (StiDigHsBoard *) dighs->GetBoard(digHsbSlot);
	UINT			digHsBdRev = board->GetBoardRevShadow();
 
	
	// Print Initial Message
	sprintf (buff,"  DspHs CH.%1d Coax AC performance Test ...", chan);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	// create dlog test name, comment
	sprintf (test_name_buff, "  DspHs CH.%1d Coax AC performance Test", chan);    	
	// Initial DLOG Header
	sprintf (slot_num_buff, "AWGHS/ DIGHSB in SLOTS %d/ %d", awgHsSlot, digHsbSlot);
	tester->DLog(g_dlogSubTestNum, test_name_buff, slot_num_buff);

	// Main Test Body
	/*****************************************************/
	/* TEST DIGHSB Coax Connect Path for AC performance */
	/*****************************************************/
    sprintf (subtest_name_buff, "    AWGHS to DIGHSB Channel %1d COAX test",chan);
    //TestCoaxConnect(awgHsSlot, digHsbSlot, chan, factoryTestMode);
	
	
 return testFailed;
}

//====Swept input signal with fix sampling clock to test AC perform of coax connectors=============
BOOL CoaxConnect	(UINT awgHsSlot, 
					 UINT digHsbSlot, 
					 UINT chan,
					 UINT numPoints,				//variable input
   				     UINT numCycles,				//variable input
					 float clkFreq,					//variable input
					 double chFreq,					//variable input
					 BOOL factoryTestMode)				 
						
{
	const float		REV1_TEST_MARGIN	= 0.20f;
	const float		REV2p_TEST_MARGIN	= 0.125f;
	const int		NUM_DSPHS_POINTS	= 100;
	BOOL			testFailed	= FALSE;
	bool			dataSave	= FALSE; 
	
	char			buff[128],
					
					subtest_name_buff[128],
					test_name_buff[128],
					
	
	int				promptResult= 0;
				
	float			forceVolts  = 0.0,
					expectVolts = 0.0,
					result		= 0.0,
					margin		= 0.0,
					lowerLimit	= 0.0,
					upperLimit	= 0.0,
					*waveChan;
	

	DIGHSB_CLKSEL   clockSelect = DIGHSB_CLKSEL_DDS;		
				  
	float outTHD_dB;
	float outSINAD_dB; 
	float outSNHR; 
	float *pwrSpec;
	pwrSpec = new float[numPoints/2]; 

	StiDigHsbBoard	*board = (StiDigHsbBoard *) dighsb->GetBoard(digHsbSlot);
	UINT	   digHsbBdRev = board->GetBoardId();
	

	// Take Measurement
	// Setup to read the incoming signal from the Analog Bus
	waveChan = new float [numPoints];
		
	for(int i = 0; i<= VER_RANGES; i++)
	{
		// Connect DIGHS Channel to Coax Input 
		dighsb->Connect(digHsbSlot,chan,DIGHSB_COAX_MAP[i],DIGHSB_RANGE_NONE,DIGHSB_FILTER_BYPASS);	
		tester->WaitmSec(10);

		DigHsbSamplingConfig(digHsbSlot,chan, clockSelect, DIGHSB_TRIGGER_CPU, 0x0000,
	   				               numPoints, numCycles, clkFreq, chFreq, waveChan);
		sprintf (subtest_name_buff, "    AWGHS to DIGHSB Channel %1d %s test",chan,COAX_CONNECTION[i]);

		SignalAnalysis(numPoints, numCycles, waveChan, clkFreq, chFreq, 
					outTHD_dB, outSINAD_dB, outSNHR, pwrSpec, dataSave, COAX_CONNECTION[i]);
	}
	delete [] waveChan;
	delete [] pwrSpec ;
 return testFailed;
}


