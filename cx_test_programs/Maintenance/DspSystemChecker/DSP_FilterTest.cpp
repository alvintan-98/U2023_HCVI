#include "stdafx.h"
#include "TestExecApi.h"
#include "DspSystemChecker.h"
#include "CheckDspSystem.h"
#include "MathLib.h"

void Create_Sine_Wave (int nPoints, float waveChan [2048]);

float Freq_Resp_Test (int awgSlot, int digSlot, int awg_chan, int dig_chan, int nPoints, float waveChan [2048],
	                int M, float clock);


void Test_Check (int awgSlot, int digSlot, float result, float lowerLimit, float upperLimit, STI_UNITS, char subtest_buff [128], char slot_num_buff [128]);

extern "C" TESTAPP_API BOOL DSP_FilterTest(UINT digSlot, UINT awgSlot)
{
	BOOL    test_failed = FALSE;
	char	buff[128],
			test_name_buff[128],
			slot_num_buff[128],
			subtest_buff[128];

	int		awg_chan, dig_chan, M, nPoints, parm_chan, parm_filter; 
	float	waveChan [2048];
	float   digData[2048];
	float	PI= 4* atan (1.0);
	float	magA, clock, dbrRef, dbrReading;
	float	upperLimit, lowerLimit;
	UINT	hwVersion;
	const   double	KHZ10_LIMIT[DIG_VERSION_LAST] = {-3.0,-7.0};

	const    char    *version_number;    //Added 9/19/06 rer
StiFlashHeader	eeprom;
	awg->ReadEEPromHeader(awgSlot,eeprom);
	
	version_number = eeprom.GetBoardVersion(); //Added 9/19/06 rer
	M = 1;
	clock = 25.0e6;
	failures = 0;
	nPoints = 250;
	dbrRef = 0;


	parm_chan	  = tester->GetParmInt("Channel");
	parm_filter	  = tester->GetParmInt("Filter");

	if (parm_chan > 2) 
		parm_chan =  0;
	
	if (parm_filter > 2) 
		parm_filter = 0;
	

	// create trace log
	sprintf (buff,"DIG/ AWG Filter Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	// create dlog test name, comment, and dlog
	sprintf (test_name_buff, "DIG/ AWG Freq Resp Test");
	sprintf (slot_num_buff, "DIG/ AWG in SLOTS %d/ %d", digSlot, awgSlot);
	tester->DLog(g_dlogTestNum, test_name_buff, slot_num_buff);

	//Init the Boards
	dig->BoardInit(digSlot);
	awg->BoardInit(awgSlot);

	StiDigBoard *digBoard = dig->GetBoard(digSlot);
	hwVersion = digBoard->GetVersionShadow();
	if (hwVersion > DIG_VERSION_1)
		hwVersion = DIG_VERSION_1;

	Wait(1);

	//Set the Digitizer DDS Clocks
	dig->SetClock(digSlot, DIG_CHAN1, DIG_CLOCK_A, clock);
	dig->SetClock(digSlot, DIG_CHAN2, DIG_CLOCK_B, clock);


	//Select the Digitizer clock
	dig->SelectClock(digSlot,DIG_CHAN1,DIG_CLOCK_A);
	dig->SelectClock(digSlot,DIG_CHAN2,DIG_CLOCK_B);


	//set the signal path for the digitizer coax input of J1
	dig->Connect(digSlot,DIG_CHAN1,DIG_AUX_J1,DIG_NO_FILTER,DIG_RANGE_1V,DIG_AC_COUPLED,DIG_50OHM);

	
	//Set the AWG DDS Clocks
	awg->SetClock(awgSlot, AWG_CHAN1, AWG_CLOCK_A, clock);
	awg->SetClock(awgSlot, AWG_CHAN2, AWG_CLOCK_B, clock);


	//Select the AWG clock
	awg->SelectClock(awgSlot,AWG_CHAN1,AWG_CLOCK_A);
	awg->SelectClock(awgSlot,AWG_CHAN2,AWG_CLOCK_B);

		
	awg_chan = AWG_CHAN1;
	dig_chan = DIG_CHAN1;


	awg->Disconnect(awgSlot, awg_chan);
	//set the signal path for the AWG coax output of J1
	awg->Connect(awgSlot,awg_chan,AWG_AUX_J1,AWG_FILTER_2MHZ);

	//set the signal path for the digitizer coax input of J1
	dig->Connect(digSlot,dig_chan,DIG_AUX_J1,DIG_NO_FILTER,DIG_RANGE_1V,DIG_AC_COUPLED,DIG_50OHM);
    
	awg->SetFS(awgSlot,awg_chan,AWG_RANGE_2V, 0.85,AWG_50OHM,AWG_AUX_J1);


	if ((parm_chan == 0 || parm_chan == 1) && (parm_filter == 1 || parm_filter == 0))
	{
	sprintf(subtest_buff, "  DIG/ AWG Chan 1 2MHz 100kHz LPF Level Test");
	
	//upperLimit = 2.25;
	//lowerLimit = 1.75;
	upperLimit = 0.9;
	lowerLimit = 0.4;

	sprintf(subtest_buff, "  Chan A 2MHz LPF 100kHz Gain Test" );
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrRef = magA;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_V, subtest_buff, slot_num_buff);

	upperLimit = +2.00;
	lowerLimit = -3.00;

	clock = 20.48e06;
	sprintf(subtest_buff, "  Chan A 2MHz LPF 10kHz Freq Resp Test" );
	nPoints = 2048; //to create a 10kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, KHZ10_LIMIT[hwVersion], upperLimit, U_dB, subtest_buff, slot_num_buff);

	clock = 25e06;
	sprintf(subtest_buff, "  Chan A 2MHz LPF 440kHz Freq Resp Test" );
	nPoints = 57; //to create a 440kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan A 2MHz LPF 1MHz Freq Resp Test" );
	nPoints = 25; //to create a 1MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);

	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;

	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan A 2MHz LPF 1.56MHz Freq Resp Test" );
	nPoints = 16; //to create a 1.56MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);

	dbrReading = (log10(magA/dbrRef))*20;
 	
	magA = dbrReading;

	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan A 2MHz LPF 4.16MHz Freq Resp Test" );
	nPoints = 6; //to create a 4.16MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	
	upperLimit = -12.00;
	lowerLimit = -40.00; //-19.00;  rejection of filter doesn't have a lower limit

	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	}

	if ((parm_chan == 0 || parm_chan == 1) && (parm_filter == 2 || parm_filter == 0))
	//if (parm_filter == 2 || parm_filter == 0)
	{
	awg->Connect(awgSlot,awg_chan,AWG_AUX_J1,AWG_FILTER_5MHZ);

	//upperLimit = 2.25;
	//lowerLimit = 1.75;
	upperLimit = 0.9;
	lowerLimit = 0.4;
		
	sprintf(subtest_buff, "  Chan A 5MHz LPF 100kHz Gain Test" );
	nPoints = 250; //to create a 100kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	
	awg->LoadWaveform(awgSlot,AWG_CHAN1,0,nPoints, waveChan);
	awg->Start(awgSlot, awg_chan, 0x00000, nPoints,AWG_TRIGGER_CPU);
	dig->MeasureSetup(digSlot,dig_chan,DIG_MAG,M,clock);
	Wait(0.2);
	dig->Start(digSlot,dig_chan,0x0000,nPoints,DIG_TRIGGER_CPU);
	dig->ReadArray(digSlot,dig_chan,0x0000,nPoints,digData, NULL);
	
	dbrRef = digData[0];
		
	Test_Check (awgSlot, digSlot, dbrRef, lowerLimit, upperLimit, U_V, subtest_buff, slot_num_buff);
	
	upperLimit = 2.00;
	lowerLimit = -3.00;

	clock = 20.48e06;
	sprintf(subtest_buff, "  Chan A 5MHz LPF 10kHz Freq Resp Test" );
	nPoints = 2048; //to create a 10kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, KHZ10_LIMIT[hwVersion], upperLimit, U_dB, subtest_buff, slot_num_buff);

	clock = 25e06;
	sprintf(subtest_buff, "  Chan A 5MHz LPF 440kHz Freq Resp Test" );
	nPoints = 57; //to create a 440kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan A 5MHz LPF 1MHz Freq Resp Test" );
	nPoints = 25; //to create a 1MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan A 5MHz LPF 3.57MHz Freq Resp Test" );
	nPoints = 7; //to create a 3.57MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	
	sprintf(subtest_buff, "  Chan A 5MHz LPF 5MHz Freq Resp Test" );
	nPoints = 5; //to create a 5MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	if (!strcmp(version_number,"01")) // changed from revision number to version number 9/19/06 rer
		upperLimit = -4.00;			// limit changed for 5MHz LPF on -01 board
	else
		upperLimit = -10.00;
		lowerLimit = -25.00;
	
	sprintf(subtest_buff, "  Chan A 5MHz LPF 6.25MHz Freq Resp Test" );
	nPoints = 4; //to create a 6.25MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	}


	awg_chan = AWG_CHAN2;
	dig_chan = DIG_CHAN2;
	
	//set the signal path for the digitizer coax input of J1
	dig->Connect(digSlot,DIG_CHAN2,DIG_AUX_J1,DIG_NO_FILTER,DIG_RANGE_1V,DIG_AC_COUPLED,DIG_50OHM);
	awg->Connect(awgSlot,awg_chan,AWG_AUX_J1,AWG_FILTER_2MHZ);

	awg->SetFS(awgSlot,awg_chan,AWG_RANGE_2V, 0.85,AWG_50OHM,AWG_AUX_J1);

	//upperLimit = 2.25;
	//lowerLimit = 1.75;
	upperLimit = 0.9;
	lowerLimit = 0.4;

	if ((parm_chan == 0 || parm_chan == 2) && (parm_filter == 1 || parm_filter == 0))
	{
	sprintf(subtest_buff, "  Chan B 2MHz LPF 100kHz Gain Test" );
	nPoints = 250; //to create a 100kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrRef = magA;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_V, subtest_buff, slot_num_buff);

	upperLimit = 2.00;
	lowerLimit = -3.00;

	clock = 20.48e06;
	sprintf(subtest_buff, "  Chan B 2MHz LPF 10kHz Freq Resp Test" );
	nPoints = 57; //to create a 10kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, KHZ10_LIMIT[hwVersion], upperLimit, U_dB, subtest_buff, slot_num_buff);

	clock = 25e06;
	sprintf(subtest_buff, "  Chan B 2MHz LPF 440kHz Freq Resp Test" );
	nPoints = 57; //to create a 440kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan B 2MHz LPF 1MHz Freq Resp Test" );
	nPoints = 25; //to create a 1MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	sprintf(subtest_buff, "  Chan B 2MHz LPF 1.56MHz Freq Resp Test" );
	nPoints = 16; //to create a 1.56MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
		
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	upperLimit = -12.00;
	lowerLimit = -40.00; //-19.00; rejection of filter doesn't have a lower limit

	sprintf(subtest_buff, "  Chan B 2MHz LPF 4.16MHz Freq Resp Test" );
	nPoints = 6; //to create a 4.16MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	
	magA = Freq_Resp_Test (awgSlot, digSlot, awg_chan, dig_chan, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	}


	if ((parm_chan == 0 || parm_chan == 2) && (parm_filter == 2 || parm_filter == 0))
	{
	awg_chan = AWG_CHAN2;
	dig_chan = DIG_CHAN2;

	awg->Connect(awgSlot,awg_chan,AWG_AUX_J1,AWG_FILTER_5MHZ);

	//upperLimit = 2.25;
	//lowerLimit = 1.75;
	upperLimit = 0.9;
	lowerLimit = 0.4;

	sprintf(subtest_buff, "  Chan B 5MHz LPF 100kHz Gain Test" );
	nPoints = 250; //to create a 100kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	awg->LoadWaveform(awgSlot,AWG_CHAN2,0,nPoints, waveChan);
	awg->Start(awgSlot, awg_chan, 0x00000, nPoints,AWG_TRIGGER_CPU);
	dig->MeasureSetup(digSlot,dig_chan,DIG_MAG,M,clock);
	Wait(0.2);
	dig->Start(digSlot,dig_chan,0x0000,nPoints,DIG_TRIGGER_CPU);
	dig->ReadArray(digSlot,dig_chan,0x0000,nPoints,digData, NULL);
	dbrRef = digData[0];	
	Test_Check (awgSlot, digSlot, dbrRef, lowerLimit, upperLimit,U_V, subtest_buff, slot_num_buff);

	upperLimit = 2.00;
	lowerLimit = -3.00;
		
	sprintf(subtest_buff, "  Chan B 5MHz LPF 440kHz Freq Resp Test" );
	nPoints = 57; //to create a 440kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);

	upperLimit = 2.00;
	lowerLimit = -3.00;

	clock = 20.48e06;
	sprintf(subtest_buff, "  Chan B 5MHz LPF 10kHz Freq Resp Test" );
	nPoints = 2048; //to create a 10kHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, KHZ10_LIMIT[hwVersion], upperLimit, U_dB, subtest_buff, slot_num_buff);

	clock = 25e06;
	sprintf(subtest_buff, "  Chan B 5MHz LPF 1MHz Freq Resp Test" );
	nPoints = 25; //to create a 1MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
		
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	
	sprintf(subtest_buff, "  Chan B 5MHz LPF 3.57MHz Freq Resp Test" );
	nPoints = 7; //to create a 3.57MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
		
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	
	sprintf(subtest_buff, "  Chan B 5MHz LPF 5MHz Freq Resp Test" );
	nPoints = 5; //to create a 5MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	
	if (!strcmp(version_number,"01")) // Changed from revision number to version number 9/19/06 rer
		upperLimit = -4.00;				// limit changed for 5MHz LPF on -01 board
	else
		upperLimit = -10.00;
		lowerLimit = -25.00;
		
	sprintf(subtest_buff, "  Chan B 5MHz LPF 6.25MHz Freq Resp Test" );
	nPoints = 4; //to create a 6.25MHz sine wave
	Create_Sine_Wave (nPoints, waveChan);
	
	magA = Freq_Resp_Test (awgSlot, digSlot, AWG_CHAN2, DIG_CHAN2, nPoints, waveChan, M, clock);
	dbrReading = (log10(magA/dbrRef))*20;
 	magA = dbrReading;
	
	Test_Check (awgSlot, digSlot, magA, lowerLimit, upperLimit, U_dB, subtest_buff, slot_num_buff);
	}

	// clean up
	if (failures > 0)
	{
		test_failed = true;
		tester->SetFailed();
		sprintf (buff,"...DIG/ AWG Filter Test in SLOTS %d/ %d FAILED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);

	} // if test_failed
	else 
	{
		sprintf (buff,"...DIG/ AWG Filter Test Test in SLOTS %d/ %d PASSED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	} // else test_failed

	tester->DLog(g_dlogTestNum, test_name_buff, slot_num_buff);

	g_dlogTestNum += 100;



	return test_failed;
	
}



const double TWO_PI = 8.0 * atan (1.0);

void Create_Sine_Wave (int nPoints, float waveChan [])
{
	float	w;
	int		i;

	for (i=0;i<nPoints;i++)
	{
		w = TWO_PI*i/nPoints;
		waveChan [i] = sin (w); 
	}
}




void Test_Check (int awgSlot, int digSlot, float result, float lowerLimit, float upperLimit, STI_UNITS units, char subtest_buff [128], char slot_num_buff [128])
{

	char buff [128];
	
	// Check Limits; Show Trace Message
	if (result < lowerLimit || result > upperLimit) 
	{
		++failures;
		tester->SetFailed();
		sprintf (buff, "   %s in Slots %d/ %d FAILED", subtest_buff, digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
	}
	else 
	{
		sprintf (buff, "  %s in Slots %d/ %d PASSED", subtest_buff, digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
	}
	
	// Show DLOG
	tester->DLog(AUTONUM,subtest_buff,result,lowerLimit, upperLimit, units, slot_num_buff);
}




float Freq_Resp_Test (int awgSlot, int digSlot, int awg_chan, int dig_chan, int nPoints, float waveChan [2048],
	                int M, float clock)

{	
	float magA, *waveData;
	Wait(.5);

	waveData = new float[nPoints];
	awg->LoadWaveform(awgSlot, awg_chan,0,nPoints, waveChan);
	awg->Start(awgSlot, awg_chan, 0x00000, nPoints,AWG_TRIGGER_CPU);
	dig->MeasureSetup(digSlot,dig_chan,DIG_MAG,M,clock);
	Wait(.5);
	dig->Start(digSlot,dig_chan,0x0000,nPoints,DIG_TRIGGER_CPU);
	dig->ReadArray(digSlot,dig_chan,0x0000,nPoints,waveData, NULL);

	magA = waveData[0];
	delete[] waveData;
	return magA;
	
}	









































