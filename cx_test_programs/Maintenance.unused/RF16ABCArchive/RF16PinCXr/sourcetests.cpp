// -------------------------------------------------------------------------
// TestScape test function file.
// ------------------------------------------------------------------------- 

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Rf16PinCXr.h"
#include "Gpib\GpibIDriver.h"

#define GPIB_SPECAN 18

#define TRIQUINT_SCREEN_RESULTS_FILE_PATH "c:/triquint_drift/"
#define TRIQUINT_SCREEN_FREQ 1.50e9
#define NUM_SWEEP_POINTS 4001
#define MODULE_INPUT_POWER -44.0  //(must have decimal point)
#define SWEEP_TIME 20 //seconds integer

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

triquint_screen_info TGA_data;
float dbm[NUM_SWEEP_POINTS + 1];



void setup_analyzer(void);
int measure_settling(void);
double get_power_level(void);
void save_data( void );
void save_sweep_data( void );

extern "C" TESTAPP_API void SourceTests() 
{   //Test Program Start 
    // Start writing your test program here.

	double			result,srcLevel; //, noiseOff, noiseOn;
	float			gainA[100], gainB[100], onedbA[100], onedbB[100];
	char			tStr[200];
	int				i;
	int				tNum;
	RF16_PORT		srcPort, measPort, termPort;

	PowerUp();
	if (abortTest)						// Power up failure
		return;
	tester->WaitmSec(10);

// ************************************  A and B Source Paths  *******************************************

	tNum = 400;

	readFrequencies();												// Read in freq list and limits
																	
	srcPort = RF16_PORT4;												
	srcLevel = -20.0;

	measPort = RF16_PORT3;
	termPort = RF16_PORT2;
	//rf16->IsolatePort(RF16_PORT2);									// Term Src B Input
	rf16->Source(termPort,-100, 300e3);				// Added to properly term SRC B Isolate is a meas function
	for ( i = 1; i < numFreqs; i++ )				//remove 1 mhz rer 3/10/08
	{
		rf16->Source(srcPort,srcLevel, cgFreq[i]);
																	// A Side Source Mode
		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);

		rf16->MeasureSetup(measPort,srcLevel+7.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		gainA[i] = result-srcLevel;					

		sprintf(tStr,"Measured Gain, SRC A,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, gainA[i], cgLimit[RF16_R1_NONE][0][LOWLIM][i], cgLimit[RF16_R1_NONE][0][HIGHLIM][i], U_dB);
	}

		if (graph) // Set graph to True in Mode Variables Sequence to plot
		{
			WaitmSec(1);	//Place breakpoint here (F9) to plot SRC A response using StepPlotter
							//Invoke StepTech Plotter and plot the Variable Names: "gainA". 
							//Starting index = 0, Number of points = 63, Data type = float.
		}


	for ( i = 4; i < numFreqs; i++ )  //Skip 1,10,50,100 MHz (P1dB System spec is +10dBm min >150MHz derating to 0.06dB/MHz < 150MHz)
	{
		rf16->Source(srcPort,11.0-gainA[i], cgFreq[i]);

		rf16->MeasureSetup(measPort,11.0+2.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);
		onedbA[i] = result;

		sprintf(tStr,"Measured +11dBm Output Power, SRC A,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, result, 10.0, 12.0, U_dB);
	}

	if (graph) // Set graph to True in Mode Variables Sequence to plot
		{
			WaitmSec(1);	//Place breakpoint here (F9) to plot one dB compression using StepPlotter
							//Invoke StepTech Plotter and plot the Variable Names: "onedbA". 
							//Starting index = 0, Number of points = 63, Data type = float.
		}

		rf16->Source(srcPort,-100, 99e6);

		Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
		tester->WaitmSec(100);


	tNum = 500;

	
	srcPort = RF16_PORT2;
	measPort = RF16_PORT1;
	termPort = RF16_PORT4;						// Added to properly term SRC A Isolate is a meas function
	//rf16->IsolatePort(RF16_PORT4);									// Term Input
	rf16->Source(termPort,-100, 300e3);
	for ( i = 1; i < numFreqs; i++ )			//remove 1 mhz rer 3/10/08
	{
		rf16->Source(srcPort, srcLevel, cgFreq[i]);
																	// B Side Source Mode
		Rf16SetPort(MSB_TEST_SLOT,pinPortB,RF16_SOURCE,RF16_R1_NONE, RF16_R2_NONE,0.0);			

		rf16->MeasureSetup(measPort,srcLevel+7.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);

		gainB[i] = result-srcLevel;					

		sprintf(tStr,"Measured Gain, SRC B,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, gainB[i], cgLimit[RF16_R1_NONE][0][LOWLIM][i], cgLimit[RF16_R1_NONE][0][HIGHLIM][i], U_dB);
	}

			if (graph) // Set graph to True in Mode Variables Sequence to plot
		{
			WaitmSec(1);	//Place breakpoint here (F9) to plot SRC B response using StepPlotter
							//Invoke StepTech Plotter and plot the Variable Names: "gainB". 
							//Starting index = 0, Number of points = 63, Data type = float.
		}

	for ( i = 4; i < numFreqs; i++ )  //Skip 1,10,50,100 MHz (P1dB System spec is +10dBm min >150MHz derating to 0.06dB/MHz < 150MHz)
	{
		rf16->Source(srcPort,11.0-gainB[i], cgFreq[i]);
		
		rf16->MeasureSetup(measPort,11.0+2.0,cgFreq[i],RF16_3KHZ_BW,RF16_SCALAR);
		WaitmSec(100);
		result = rf16->Measure(measPort);
		onedbB[i] = result;

		sprintf(tStr,"Measured +11dBm Output Power, SRC B,  %8.3f MHz",cgFreq[i]/1e6);
		tester->DLog(tNum++, tStr, result, 10.0, 12.0, U_dB);
	}

			if (graph) // Set graph to True in Mode Variables Sequence to plot
		{
			WaitmSec(1);	//Place breakpoint here (F9) to plot one dB compression using StepPlotter
							//Invoke StepTech Plotter and plot the Variable Names: "onedbB". 
							//Starting index = 0, Number of points = 63, Data type = float.
		}

	rf16->Source(srcPort,-100, 99e6);

	rf16->MeasureSetup(RF16_PORT4,0,100e6,RF16_3KHZ_BW,RF16_SCALAR);
	rf16->MeasureSetup(RF16_PORT3,0,100e6,RF16_3KHZ_BW,RF16_SCALAR);
	
	Rf16SetPort(MSB_TEST_SLOT, pinPortA, RF16_SOURCE_ATTEN, RF16_R1_NONE, RF16_R2_NONE, 99e6);
	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_ISOLATION, RF16_R1_NONE, RF16_R2_NONE, 0.0);
	tester->WaitmSec(100);


/*	if ( graph )
	{
		ClearGraphs();

		MakeGraph (gainA, numFreqs, "Gain A");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][LOWLIM], numFreqs, "Gain A");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][HIGHLIM], numFreqs, "Gain A");

		MakeGraph (gainB, numFreqs, "Gain B");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][LOWLIM], numFreqs, "Gain B");
		OverlayGraph (cgLimit[RF16_R1_NONE][0][HIGHLIM], numFreqs, "Gain B");
	}
*/
}


extern "C" TESTAPP_API void DriftScreen() 
{   // 
//{TestScape Parameters Auto Generated
// Located on top of Triquint PA
//} TestScape Parameters

// Start writing your test function here.
	int result =0;

	setup_analyzer();

	result = measure_settling();
	if(result == 1)
	{
	
	save_data();

	save_sweep_data();

	}
	else
	{
		tester->WaitmSec(0);
	}
	

}


int measure_settling(void)
{
	const RF16_PORT srcPort = RF16_PORT4;

	unsigned int slot = GetRf16Slot( GetRf16Side(srcPort) );

	unsigned short	pot00 = 0,
					pot10 = 0,
					pot01 = 0,
					pot11 = 0,
					pot02 = 0,
					pot12 = 0,
					gpibAddress = GPIB_SPECAN;

	double			freq = 0.0,
					low_gain_pwr_level = 0.0,
					high_gain_pwr_level = 0.0,
					pwr_level = MODULE_INPUT_POWER,
					gain_delta= 0.0;
	float	maximum, minimum, xtreme;
	CTime theTime;

	char  buff[128];
	char  promptBuff1[128];
	char  promptBuff2[128];
	char  promptBuff[128];
	unsigned int result = 0;
	bool loopMode;
    char response_string[256] = "";
	char command_string[256] = "";
	char trace_string[NUM_SWEEP_POINTS * 14] = "";
	//char trace[2001];
	char power_level_string[40] = "";
	
	const char*		serialNumber;
	const char*		pcbserialNumber;
	const char*		paDateCode;

	strcpy(response_string, "");
	char			tStr[200];
	int				tNum, i;

	const char*		version;											//7/02/07  rer
	
	version = tester->GetGParmString("Version");						// get I2C Test Parameter from TestScape

	freq = TRIQUINT_SCREEN_FREQ;
	tNum = 9000;

	rf16->Source(srcPort,pwr_level, freq);  // set system to supply CW signal to DUT

	PowerUp();  //Turn on DIB mounted MSB power

	rf16->IsolatePort(RF16_PORT2);													// Term Input
//	rf16->IsolatePort(RF16_PORT4);													// Term Input

	Rf16SetPort(MSB_TEST_SLOT, pinPortB, RF16_SOURCE, RF16_R1_NONE, RF16_R2_NONE, 0.0);

	GpibTalk(gpibAddress, "FREQ:SPAN 10 kHz");
	GpibTalk(gpibAddress, "DISP:WIND:TRAC:Y:PDIV 10");
	GpibTalk(gpibAddress, "DISP:WIND:TRAC:Y:RLEV -10");
	GpibTalk(gpibAddress, "SWE:TIME:AUTO ON");
	GpibTalk(gpibAddress, "SWE:POIN 401");

	pot00 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 0,0);  //High Gain pot1
	pot10 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 1,0);  //High Gain pot2
	pot01 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 0,1);  //Low Gain pot1
	pot11 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 1,1);  //Low Gain pot2
	pot02 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 0,2);
	pot12 = Rf16ReadPotReg(MSB_TEST_SLOT,pinPortB, 1,2);

		sprintf(tStr,"Amp Pot 0 Reg0");
		tester->DLog(AUTONUM, tStr, pot00,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg0 ");
		tester->DLog(AUTONUM, tStr, pot10,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg1 ");
		tester->DLog(AUTONUM, tStr, pot01,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg1 ");
		tester->DLog(AUTONUM, tStr, pot11,U_INT);
		sprintf(tStr,"Amp Pot 0 Reg2 ");
		tester->DLog(AUTONUM, tStr, pot02,U_INT);
		sprintf(tStr,"Amp Pot 1 Reg2 ");
		tester->DLog(AUTONUM, tStr, pot12,U_INT);

    TGA_data.digipot_index_high_gain = findDigiPotArrayIndex(pot00,pot10);
    TGA_data.digipot_index_low_gain = findDigiPotArrayIndex(pot01,pot11);

	loopMode = tester->GetGParmBool("loopMode");
	
	
	// Prompt User to Connect to Spectrum Analyzer
		sprintf(promptBuff, "Disconnect Cable from Port 1 at Fixture and Connect to SA.  Also Verify you've entered PA Date Lot Code etc.");
		
		result = tester->PromptBox(promptBuff, PB_YESNO);
		if (result == PBR_NO)
		{
				SetFailed ();
				sprintf(tStr,"PA Drift Test Skipped by Operator");
				tester->DLog( 9999, tStr );
				return(0) ;	
		}
		else
		{
	CTime now = CTime::GetCurrentTime();
    CString timeString = now.Format("%m-%d-%Y %H:%M:%S");

	strcpy(TGA_data.module_serialnum, serialNumber = tester->GetGParmString("Serial Number"));
	strcpy(TGA_data.pcb_serialnum, pcbserialNumber = tester->GetGParmString("PCB Serial Number") );
	//strcpy(TGA_data.run_date , theTime.Format("%x"));
	strcpy(TGA_data.run_date , timeString);
	strcpy(TGA_data.part_datecode, paDateCode = tester->GetGParmString("PA Date Lot Code"));

	Rf16SetPots(MSB_TEST_SLOT, pinPortB, pot01, pot11);  //Set Low Gain mode

	Wait(2);  
		
	low_gain_pwr_level = get_power_level();

	TGA_data.low_gain_vmonitor = -99;      //code needed to get OVI voltage

	pwr_level = low_gain_pwr_level + 0.4;  //reference level for SpecAn

	Rf16SetPots( MSB_TEST_SLOT, pinPortB, pot00, pot10 );	// Set High Gain Mode

	Wait(5);

	high_gain_pwr_level = get_power_level();

	gain_delta = high_gain_pwr_level - low_gain_pwr_level;

	if ( high_gain_pwr_level < MODULE_INPUT_POWER )
			{
				SetFailed ();
				sprintf(tStr,"PA Level too low. Verify RF cable is connected to port 1");
				tester->DLog( 9999, tStr );
				return(0) ;
			}

	TGA_data.high_gain_output_power = high_gain_pwr_level;
	TGA_data.gain_delta = gain_delta;
	sprintf(tStr,"Measured High/Low,Delta,  @ %4.2f MHz",freq/1.0e6);   // added dlog
		tester->DLog(tNum++, tStr,gain_delta, 10.5, 16.0, U_dB);


//	GpibTalk(gpibAddress, "BAND:RES 1000 Hz");
//	GpibTalk(gpibAddress, "BAND:VID 100 Hz");
		
	sprintf(power_level_string, "DISP:WIND:TRAC:Y:RLEV %5.1f",pwr_level);
	GpibTalk(gpibAddress, power_level_string);
	GpibTalk(gpibAddress, "DISP:WIND:TRAC:Y:PDIV 0.1");  // should be 0.1sec

	GpibTalk(gpibAddress, "FREQ:SPAN 0");  

	sprintf(command_string,"SWE:TIME %d s",SWEEP_TIME);  //should be 20sec
	GpibTalk(gpibAddress, command_string);  

	sprintf(command_string,"SWE:POIN %d",NUM_SWEEP_POINTS);
	GpibTalk(gpibAddress, command_string);

	Wait(15);

	GpibTalk(gpibAddress, "INIT:IMM");

	//StiSba::WaitmSec (500);

    tester->WaitmSec(200);
	Rf16SetPots( MSB_TEST_SLOT, pinPortB, pot01, pot11 );	// Set to Low Gain Mode

	Wait(SWEEP_TIME);

		while(!(atol(response_string)))  // Wait for sweep
		{
			//StiSba::WaitmSec (50);
			GpibTalk(gpibAddress, "*STB?");
			StiSba::WaitmSec (500);
			GpibListen(gpibAddress, response_string, 30);
		}

//************************** Get trace data and put into array
	GpibTalk(gpibAddress, "TRAC:DATA? TRACE1"); 
	GpibListen(gpibAddress, trace_string, ( NUM_SWEEP_POINTS * 14 ));
//******************************
	
	//char*	delimiter = ",";
    //int		startpos = 1;
	//int		stoppos, loop;

	int length = strlen(trace_string);
    char *array[NUM_SWEEP_POINTS];
    int loop;
	int transition_index = 0;
	int offset_15msec = 0;
	int offset_25msec = 0;

	double num_points = NUM_SWEEP_POINTS;

	offset_15msec = (int) (15 * ( num_points -1 ))/( 1000 * SWEEP_TIME );

	offset_25msec = (int) (25 * ( num_points -1 ))/( 1000 * SWEEP_TIME );

	for(loop=0;loop<NUM_SWEEP_POINTS;loop++)	dbm[loop] = 0.0;

        char* l;
	array[0]=strtok_r(trace_string,",", &l);
  	dbm[0] = atof(array[0]); 

	double midpoint_pwr_level =0.0;
	TGA_data.max_power_15msec = 0.0;
	TGA_data.min_power_15msec = 0.0;
	TGA_data.max_power_25msec = 0.0;
	TGA_data.min_power_25msec = 0.0;

	midpoint_pwr_level = (high_gain_pwr_level + low_gain_pwr_level) / 2;
    transition_index = NUM_SWEEP_POINTS + 1;

	for(loop=1;loop<NUM_SWEEP_POINTS;loop++)
	{
        array[loop]=strtok_r(NULL,",", &l);
		//array[loop]=strtok(trace_string,",");
        if(array[loop]==NULL)
        break;
		dbm[loop] = atof(array[loop]);
		if (loop < transition_index)
		{
			if (dbm[loop] < midpoint_pwr_level) 
			{
				transition_index = loop;
			}
		}
		
		if (loop == (transition_index + offset_15msec))   // set initial min/max for 15msec
		{
			TGA_data.max_power_15msec = dbm[loop];
			TGA_data.min_power_15msec = dbm[loop];
		}

		if (loop == (transition_index + offset_25msec))   // set initial min/max for 25msec
		{
			TGA_data.max_power_25msec = dbm[loop];
			TGA_data.min_power_25msec = dbm[loop];
		}

		if (loop > (transition_index + offset_15msec))
		{
			if(dbm[loop] > TGA_data.max_power_15msec) TGA_data.max_power_15msec = dbm[loop];
			if(dbm[loop] < TGA_data.min_power_15msec) TGA_data.min_power_15msec = dbm[loop];
		}

		if (loop > (transition_index + offset_25msec))
		{
			if(dbm[loop] > TGA_data.max_power_25msec) TGA_data.max_power_25msec = dbm[loop];
			if(dbm[loop] < TGA_data.min_power_25msec) TGA_data.min_power_25msec = dbm[loop];
		}
	}

	strcpy(trace_string,"");


/*  CODE for Spectrum analyzer drift using markers

	GpibTalk(gpibAddress, "CALC:MARK2:X 10 ms"); 
		
	
	// ****************************
	GpibTalk(gpibAddress, "CALC:MARK2:MIN"); 
	GpibTalk(gpibAddress, "CALC:MARK2:Y?");
	GpibListen(gpibAddress, response_string, 20);
	minimum = atof(response_string);
	GpibTalk(gpibAddress, "CALC:MARK2:MODE DELT");
	GpibTalk(gpibAddress, "CALC:MARK2:X 20 s");
	//GpibTalk(gpibAddress, "CALC:MARK2:MAX");
	GpibTalk(gpibAddress, "CALC:MARK2:Y?");
	GpibListen(gpibAddress, response_string, 20);
	//maximum = atof(response_string);

	//xtreme = abs(maximum) - abs(minimum);

	//*************************************
	GpibTalk(gpibAddress, "CALC:MARK1:MODE DELT");

	GpibTalk(gpibAddress, "CALC:MARK1:X 20 s");

	GpibTalk(gpibAddress, "CALC:MARK1:Y?"); 
	//GpibListen(gpibAddress, response_string, 20);

	TGA_data.drift_dB = atof(response_string);
*/


	TGA_data.drift_15msec_dB = TGA_data.max_power_15msec - TGA_data.min_power_15msec;
	TGA_data.drift_25msec_dB = TGA_data.max_power_25msec - TGA_data.min_power_25msec;
	
	Rf16SetPots( MSB_TEST_SLOT, pinPortB, pot00, pot10 );	// Set High Gain Mode -- cleanup

	sprintf(tStr,"Measured PA Drift, SRC B,  @ %4.2f MHz",freq/1.0e6);   // added dlog
		//tester->DLog(tNum++, tStr, TGA_data.drift_25msec_dB, -0.15, 0.15, U_dB);
///7/02/07

// Only dlog pass fail on -02 modules all other module types will not have limits. Data collection only.
	if ( !strcmp(version,"02") )
	{
		tester->DLog(tNum++, tStr, TGA_data.drift_25msec_dB, -0.15, 0.15, U_dB);
	}
	else if ( !strcmp(version,"01") || !strcmp(version,"12"))
	{
		tester->DLog(tNum++, tStr, TGA_data.drift_25msec_dB, U_dB);
	}
		
	return(1);
		}
}


double get_power_level()
{
	unsigned short gpibAddress = GPIB_SPECAN;
    char response_string[256] = "";
	double level = 0.0;

	//GpibTalk(gpibAddress, "FREQ:SPAN 10 kHz");
	GpibTalk(gpibAddress, "INIT:IMM");
	Wait(0.3);

	while(!(atol(response_string)))  // Wait for sweep
	{
		//StiSba::WaitmSec (50);

		//GpibPollStatusRegister(gpibAddress, response_string);
		GpibTalk(gpibAddress, "*OPC?");
		Wait(0.50);
		GpibListen(gpibAddress, response_string, 30);
	}


	strcpy(response_string, "");
	//GpibTalk(gpibAddress, "CALC:MARK1:STAT ON");
	GpibTalk(gpibAddress, "CALC:MARK1:MODE POS");
	GpibTalk(gpibAddress, "CALC:MARK1:MAX");

	GpibTalk(gpibAddress, "CALC:MARK1:Y?");
	GpibListen(gpibAddress, response_string, 20);

	level = atof(response_string);

	return level;

}


void setup_analyzer()
{
    int gpibAddress = GPIB_SPECAN;
    char response_string[256] = "";
	char command_string[256] = "";
	double level = 0.0;
	double freq = TRIQUINT_SCREEN_FREQ ;

	//GpibTalk(gpibAddress, ":SYST:ERR?");

	GpibTalk(gpibAddress, "*IDN?");
	StiSba::WaitmSec (50);
	GpibListen(gpibAddress, response_string, 30);
	printf("%s\n", response_string);

	GpibTalk(gpibAddress, "*RST");

	sprintf(command_string,"FREQ:CENT %4.2f MHz",freq/1.0e6);

	GpibTalk(gpibAddress, command_string);

	GpibTalk(gpibAddress, "FREQ:SPAN 10 kHz");
	GpibTalk(gpibAddress, "BAND:RES 1 kHz");
	GpibTalk(gpibAddress, "BAND:VID 300 Hz");
	GpibTalk(gpibAddress, "POW:ATT 5 dB");
 
	strcpy(response_string, "");

	GpibTalk(gpibAddress, "INIT:CONT OFF");
	
	GpibTalk(gpibAddress, "INIT:IMM");

	Wait(3);
	
	// single sweep mode

	//level = get_power_level();

	return ;
}


void save_data( void )
{

	char	filename_string[100] = TRIQUINT_SCREEN_RESULTS_FILE_PATH;
	char    data_string[200] = "";

	double  freq = TRIQUINT_SCREEN_FREQ;

	FILE *output_file;
//
	CTime now = CTime::GetCurrentTime();
    CString timeString = now.Format("%m-%d-%Y %H:%M:%S");
//
//	CTime theTime;      // Aaren
	
//	theTime = CTime::GetCurrentTime(); // Aaren

	//fputs("hello", output_file);
	//fprintf( output_file, "%s%c", s, c );   // strings and chars	
	//fprintf( output_file, "%d\n", i );      // integer
	//fprintf( output_file, "%f\n", fp );     // double

	//strcat(filename_string , theTime.Format("%Y-%m-%d_%H%M_TGA_Data_")); // Aaren
	//strcat(filename_string , now.Format("%m-%d-%Y_%H:%M:%S_M_TGA_Data_"));  //???won't work causes fprintf error
	strcat(filename_string , now.Format("%Y-%m-%d_%H%M_TGA_Data_"));
	strcat(filename_string, TGA_data.module_serialnum);

	strcat(filename_string, ".txt");

	output_file = fopen( filename_string, "w" );

	fprintf(output_file, "##Original File Name      =,%s\n",filename_string);
	fprintf(output_file, "##Module Serial Number    =,%s\n",TGA_data.module_serialnum);
	fprintf(output_file, "##PCB(Jabil) Serial Number=,%s\n",TGA_data.pcb_serialnum);
	fprintf(output_file, "##Triquint Date Code      =,%s\n",TGA_data.part_datecode);
	fprintf(output_file, "##Characterization Date   =,%s\n",TGA_data.run_date);
	fprintf(output_file, "##Frequency [MHz]         =,%f\n",freq/1.0e6);
	fprintf(output_file, "##High Gain Digipot Index =,%d\n",TGA_data.digipot_index_high_gain);
	fprintf(output_file, "##Low Gain Digipot Index  =,%d\n",TGA_data.digipot_index_low_gain);
	fprintf(output_file, "##Low Gain Vmonitor [V]   =,%f\n",TGA_data.low_gain_vmonitor);
	fprintf(output_file, "##High Gain Output Power  =,%f\n",TGA_data.high_gain_output_power);
	fprintf(output_file, "##High/Low Gain Delta     =,%f\n",TGA_data.gain_delta);
	fprintf(output_file, "##Settling Drift@15ms[dB] =,%f\n",TGA_data.drift_15msec_dB);
	fprintf(output_file, "##Settling Drift@25ms[dB] =,%f\n",TGA_data.drift_25msec_dB);
	fprintf(output_file, "\n");
	fclose( output_file );


    // Write to summary file
	sprintf(data_string,"%s",TGA_data.module_serialnum);
	sprintf(data_string,"%s,%s",data_string,TGA_data.pcb_serialnum);
	sprintf(data_string,"%s,%s",data_string,TGA_data.part_datecode);
	sprintf(data_string,"%s,%s",data_string,TGA_data.run_date);
//	strcat(data_string, "##Frequency               = ,%f\n",freq);
	sprintf(data_string,"%s,%f",data_string,TGA_data.high_gain_output_power);
	sprintf(data_string,"%s,%f",data_string,TGA_data.gain_delta);
	sprintf(data_string,"%s,%f",data_string,TGA_data.drift_15msec_dB);
	sprintf(data_string,"%s,%f",data_string,TGA_data.drift_25msec_dB);
	sprintf(data_string,"%s,%d",data_string,TGA_data.digipot_index_high_gain);
	sprintf(data_string,"%s,%d",data_string,TGA_data.digipot_index_low_gain);
	sprintf(data_string,"%s,%f",data_string,TGA_data.low_gain_vmonitor);
 	sprintf(data_string,"%s\n",data_string);

	strcpy(filename_string,TRIQUINT_SCREEN_RESULTS_FILE_PATH);

	strcat(filename_string, "Drift_Screen_summary.csv");

	if(!(fopen( filename_string, "r") ) )
	{
		fopen( filename_string, "w");

		fprintf(output_file,"Module Serial#,PCB Serial#,TGA8652 Lot#,Screen Date,");
		fprintf(output_file,"High Gain Output Power,High/Low Gain Delta,Drift after 15msec,");
		fprintf(output_file,"Drift after 25msec,High Gain Digipot Index,Low Gain Digipot Index,Low Gain Voltage\n");
		fprintf(output_file, "##\n");
		fprintf(output_file, "##\n");

		fclose (output_file);
	}

	output_file = fopen( filename_string, "a+" );

	fprintf(output_file, data_string);

	fclose( output_file );
	//system( "type fprintf.out" );
}

void save_sweep_data( void )
{

	char	filename_string[100] = TRIQUINT_SCREEN_RESULTS_FILE_PATH;
	char    data_string[200] = "";
	int		loop = 0;

	double  freq = TRIQUINT_SCREEN_FREQ;
	double  sweep_period = 0.0;
	double  sweep_points = NUM_SWEEP_POINTS ;
	double  sweep_time = SWEEP_TIME ;

	FILE *output_file;

	CTime now = CTime::GetCurrentTime();
    CString timeString = now.Format("%m-%d-%Y %H:%M:%S");

	strcat(filename_string , now.Format("%Y-%m-%d_%H%M_TGA_Data_"));
	strcat(filename_string, TGA_data.module_serialnum);

	strcat(filename_string, "_sweep.csv");

	output_file = fopen( filename_string, "w" );

	sweep_period = sweep_time / ( sweep_points - 1 )  ;

	fprintf(output_file, "##Original File Name      =,%s\n",filename_string);
	fprintf(output_file, "##Module Serial Number    =,%s\n",TGA_data.module_serialnum);
	fprintf(output_file, "##PCB(Jabil) Serial Number=,%s\n",TGA_data.pcb_serialnum);
	fprintf(output_file, "##Triquint Date Code      =,%s\n",TGA_data.part_datecode);
	fprintf(output_file, "##Characterization Date   =,%s\n",TGA_data.run_date);
	fprintf(output_file, "##Frequency [MHz]         =,%f\n",freq/1.0e6);
	fprintf(output_file, "##High Gain Digipot Index =,%d\n",TGA_data.digipot_index_high_gain);
	fprintf(output_file, "##Low Gain Digipot Index  =,%d\n",TGA_data.digipot_index_low_gain);
	fprintf(output_file, "##Low Gain Vmonitor [V]   =,%f\n",TGA_data.low_gain_vmonitor);
	fprintf(output_file, "##High Gain Output Power  =,%f\n",TGA_data.high_gain_output_power);
	fprintf(output_file, "##High/Low Gain Delta     =,%f\n",TGA_data.gain_delta);
	fprintf(output_file, "##Settling Drift@15ms[dB] =,%f\n",TGA_data.drift_15msec_dB);
	fprintf(output_file, "##Settling Drift@25ms[dB] =,%f\n",TGA_data.drift_25msec_dB);
	fprintf(output_file, "##\n");
	fprintf(output_file, "##Number of Points        =,%5.0f\n",sweep_points);
	fprintf(output_file, "##Sweep Time [sec]        =,%f\n",sweep_time);
	fprintf(output_file, "##Sweep Period [sec]      =,%f\n",sweep_period);
	fprintf(output_file, "##PIN Module Input Power  =,%2.1f\n",MODULE_INPUT_POWER);
	fprintf(output_file, "##MAX Low Gain Pout 15ms  =,%f\n",TGA_data.max_power_15msec);
	fprintf(output_file, "##MIN Low Gain Pout 15ms  =,%f\n",TGA_data.min_power_15msec);
	fprintf(output_file, "##MAX Low Gain Pout 25ms  =,%f\n",TGA_data.max_power_25msec);
	fprintf(output_file, "##MIN Low Gain Pout 25ms  =,%f\n",TGA_data.min_power_25msec);
	fprintf(output_file, "##\n");
	fprintf(output_file, "##\n");
	fprintf(output_file, "##\n");
	fprintf(output_file, "##\n");
	fprintf(output_file, "##START SWEEP DATA\n");

	for(loop=0;loop<NUM_SWEEP_POINTS;loop++)
    {
	fprintf(output_file,"%f , %f\n", sweep_period * loop, dbm[loop]);
    }

	fprintf(output_file, "##END SWEEP DATA\n");

	fclose( output_file );

}