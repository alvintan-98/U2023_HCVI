//
// Copyright (C) LTX Corporation 2008
//               ALL RIGHTS RESERVED
//
// Author: Naomi Nguyen 
// Module: Meter_DC_Tests.cxx
// Created: May 21, 2008
// Description:
//

#include "Meter_DC_Noise_Tests.hxx"
#include "dctm_lib.hxx"
#include "dctm_char_tests.hxx"
#include "TestExecApi.h"
#include "LbSupport.h"        // Must be before TestExecApi.h

// Local file variables

static const int METER_BOX_GPIB_ADDR = 24;
static int valMR = 0;

/*
//TODO dynamically allocate this memory
static double dataArray[65536][2][4][4];   //65536 Meter,Range,Channel
static double diffDataArray[65536][4][4];   //65536,Range,Channel
static double dataArrayLowFreq[256][2][4][4];
static double diffDataArrayLowFreq[65536][4][4];   //65536,Range,Channel
static double dataArraySrc[65536][4][4];
static double plotArray[65536][16];
static double diffPlotArray[65536][16]; 
static double diffPlotArray2[65536][16];
*/
static double dataArray[65536][2][4][4];   //65536 Meter,Range,Channel
static double diffDataArray[65536][4][4];   //65536,Range,Channel
static double dataArrayLowFreq[256][2][4][4];
static double diffDataArrayLowFreq[65536][4][4];   //65536,Range,Channel
static double dataArraySrc[65536][4][4];
static double plotArray[65536][16];
static double diffPlotArray[65536][16]; 
static double diffPlotArray2[65536][16];

int brdSerialNum;

unsigned int chicklet_status;
unsigned int chicklet_slot;

static unsigned short hvlb_cpld_reg[24] =
{
  3, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0
};


// Macro Definition ************************************************************
#define DCTM_INFO_STRING_LEN 1024


/*************************************************************************************************/

void DCMeter_MeasureNoise_Tests(Opvar_struct opvar, local_struct local, int &noTest, int &noFails)
{
	diagDlogHelper* pDlog;
	GnuPlot*        pPlot;
	DiagCriteriaFlt dlogF;
	boolean rtnBool = true;                 // AND the dlogBool result with this for each parameter
	boolean dlgBool = false;                // true=pass from dlogF between function
	boolean passBool = false;               // pass/fail test result
	int parameterRangeNum = 1;
	int parameterRangeMax = 4;
	char rangeString[512];
	char message2[1024];
	UINT  OviSlot;
	UINT  SbaSlot;
	unsigned long long	meter_SIO_relays =		0 | 
							 					DCTM_CONN_RELAY_DMHP_DMLP |
							 					DCTM_CONN_RELAY_DMLP_GND |
							 					0 | 
												0;
		/*meter_input_relays = DCTM_CONN_RELAY_DSDZ_CDZ | 
		                     DCTM_CONN_RELAY_DMHD_DMHP | 
							 DCTM_CONN_RELAY_DMLD_DMLP | 
							 DCTM_CONN_RELAY_CMH_DMHD | 
							 DCTM_CONN_RELAY_CML_DMLD; */

	unsigned long long	meter_BKPL_relays =		DCTM_CONN_RELAY_DSDZ_BDZ | 
							 					DCTM_CONN_RELAY_DMHP_DMLP |
							 					DCTM_CONN_RELAY_DMLP_GND |
							 					DCTM_CONN_RELAY_BMH_DMHD | 
												DCTM_CONN_RELAY_BML_DMLD;							 

    unsigned long long meter_input_relays;

	//read meter parameters
	unsigned int SampleSize = local.Samplesize != 0 ? local.Samplesize : 65536;            // num of samples per trigger.
	unsigned int sampleSize = local.MtrMode == 0 /*AVERAGE*/? local.NoOfTrigger : ( local.MtrMode == 1 /*ACQUIRE*/? SampleSize*local.NoOfTrigger : SampleSize);
	long int sampleWait;              //amout of time to wait for sampling to end
	double highMeterArray[MAX_SAMPLE_SIZE], lowMeterArray[MAX_SAMPLE_SIZE];
	double diffMeterArray[MAX_SAMPLE_SIZE];
    double sourceValRet[MAX_SAMPLE_SIZE];       //returns the value of the source during meter read
	double highMeterAverage = 0, lowMeterAverage = 0, meterOffset = 0;
	double diffMeterAverage = 0;
	//noise calculation variables 
	double highMeterRMSNoise =0, lowMeterRMSNoise =0, highMeterPKNoise =0, lowMeterPKNoise =0, diffMeterPKNoise =0;
	double highMeterNoiseDensity, lowMeterNoiseDensity;
	double diffMeterRMSNoise =0, diffMeterNoiseDensity=0;
	//reporting parameters
	double meterNoiseUpperLimit= 0;     //   50uV Temp TBD
	double meterNoiseLowerLimit= 0;     //   50uV Temp TBD
	const double meterNoiseTarget= 0;    //   50uV Temp TBD
	double meterOffsetUpperLimit= 0;    //   1 mV Temp TBD
	double meterOffsetLowerLimit= 0;    //   1 mV Temp TBD
	const double meterOffsetTarget= 0;   //   0 mV Temp TBD

	double beforeDelay, betweenDelay; 
	long unsigned long average;
	long unsigned int noofAverages;

	long int sampleFreq;
	unsigned int numOfPlots;
	char fileName[1024] = "GnuPlot.Dat";
	char* plotNames[16];
	char* diffPlotNames[16]; // 4 channels, ranges 20mV and 100mV
	char* diffPlotNames2[16]; // 4 channels, ranges 200mV and 11V
	char plotTitle[1024];
	StiFlashHeader eeprom;
	const char *eepromString;
	unsigned char cage_number;
	int result;
	unsigned char pogo_section, dc_chan; 
	char message[256];
	const char *strRes;

	//Set the noise Limits             range          20mv,   100mV,  200mV,     11V
	//Hydra meter Specs  sheet values                 27uV ,   29uV,  31uV       157uV
	const double meterNoiseLowerLimitArray[] = {-0.000027,-0.000029,-0.000031,-0.000157};  
	const double meterNoiseUpperLimitArray[] = {0.000027,0.000029,0.000031,0.000157}; 

	const double meterOffsetLowerLimitArray[]= {-0.000142,-0.000493,-0.000690,-0.0117};
	const double meterOffsetUpperLimitArray[]= {0.000142,0.000493,0.000690,0.0117};

        //set up string array for reporting
	char *rangeStringArray[4] = {(char *)"20mV Range",(char *)"100mV Range",(char *)"200mV Range",(char *)"11V Range"};
	double rangeValueArray[4] = {0.02,0.099,0.199,11.0};
	char parameterString[512];


	pDlog = new diagDlogHelper( (char*)"", 4 /*numChans*/, 12 /*column width*/, 6 /*precision*/);
	pPlot = new GnuPlot();
	pDlog->SetSimulationAsPass();
	pDlog->SimulatedDataIsNotAvailable();
	pDlog->Program_SingleStepMode = opvar.SingleStepMode;
	pDlog->Program_BreakInTestNum = opvar.BreakInTestNum;

	//Init the SBA Syncbus
	// Get pointer to instrument drivers  TODO: move into TesterConfigurationChecks
	pSbaDriver = (StiSba *) GetIDriverPointer(TH_SLOT_SBA);
	pMeterManDriver = (StiMeterMan *) GetIDriverPointer(BOX_METERMAN);
	pDctmDriver = (Dctm*) GetIDriverPointer(TH_SLOT_DCTM);
	if( pDctmDriver == NULL )
	{
		dlogF.printf( "Internal Software Error: Could not get pointer to Instrument Driver\n");
		return;
	}

	switch  (local.Meter_to_DUT_Path) 
	{
		case 0:  // SPIO
		{
			meter_input_relays = meter_SIO_relays;
			dlogF.printf( "Specialty Connection Mode.\n");
			break;
		}
		case 1:  // BP
		{
			meter_input_relays = meter_BKPL_relays;
			dlogF.printf( "Backplane Connection Mode.\n");
			break;
		}
		default: 
		{
			printf( "Wrong DUT Meter connections \n"); 
			return;
		}
	}

	for ( int slotNum = 1; slotNum < OEM_TOTAL_SLOTS; slotNum++)
	{
		// Skip Slots not selected
		if (  !IsUserSelectedSlot(opvar.SlotNums, slotNum) ) 
			continue; 
		// Skip Slots without the correct Board Type
		if (StiIDriver::GetBoardType(slotNum) != TH_SLOT_DCTM) 
			continue;

		result = pDctmDriver -> ReadEEPromHeader(slotNum, eeprom);
		eepromString = eeprom.GetSerialNumber();
		int BoardSerialNum = atoi(eepromString);
		dlogF.printf("\n      Board Serial Number %d\n",BoardSerialNum);

		SbaSlot = SbaSlotForCageSlot(slotNum);
		pSbaDriver->BoardInit(SbaSlot);
		pSbaDriver->SyncBusInit(SbaSlot);
		boolean isOK = !pDctmDriver->BoardInit( slotNum );
		StiIDriver::WaitmSec(25);
		if ( isOK == false )
		{
			dlogF.printf( "Instrument Error: Could not initialize board slot: %d\n", opvar.SlotNums);
			return;
		}

		if ( local.debugCode)
         pDctmDriver->SetDebug(DCTM_DEBUG_DATA);
		 
		for (unsigned char filter_choice = dctm_char_tests::LOWPASS_200kHz; filter_choice <= dctm_char_tests::BYPASS; filter_choice++)
		{

			for ( int chanNum=1; chanNum<=4; chanNum++)
			{
				pDlog->DefineTest((char*)"dctm_char: DCMeter_MeasureNoise_Test",  (char*)"912-1123-00F00", slotNum, chanNum,  (char*)"_CHX", (char*)"_CH"); 
				pDlog->DataLogTestTitle();
				pDctmDriver->SetDefault(slotNum, chanNum,DCTM_STAGE_DC);
				//select filter type
				pDctmDriver->SetDCMsrFilter(slotNum, chanNum, (DCTM_DMSR_FILTER)filter_choice);
				StiIDriver::WaitmSec(1);

				for ( unsigned int i = 0;  i < sampleSize;  i++ )
				{
					highMeterArray[i]=0;
					lowMeterArray[i]=0;
				}   
				for ( unsigned int i = 10;  i < 20;  i++ ) 
					lowMeterArray[i]=6;

				//set the meter internal relays
				pDctmDriver->ConnectDC(slotNum,chanNum,meter_input_relays);
				pDctmDriver->WaitmSec(1);

				// Select SPIO DZ for quadrant
				cage_number = (slotNum / OEM_TESTHEAD_SLOTS);
				if (cage_number == 0)
					hvlb_switch_on(HVLB_SEL_DZ1);
				else if (cage_number == 1)
					hvlb_switch_on(HVLB_SEL_DZ2);
				else if (cage_number == 2)
					hvlb_switch_on(HVLB_SEL_DZ3);
				else if (cage_number == 3)
					hvlb_switch_on(HVLB_SEL_DZ4);

				StiIDriver::WaitmSec(25);	

				if (filter_choice == dctm_char_tests::LOWPASS_200kHz) // break once for both filter types
				{
					sprintf(message2, "Slot %d and Channel %d : Connect the Mecca-hi, Mecca-low and DZ on the HVLB to ground", slotNum, chanNum);
					pDlog->BreakWhenSelected((char *) message2);
				}

				/********   Set up the sampling parameters     *********/
				//for meter ranges = 20mv,100mv,200mv,11V
				for (unsigned int rangeIndex = 0; rangeIndex < DCTM_DMSR_RANGE_NUM; rangeIndex++)
				{
					// Only execute selected ranges
					//if (IsUserSelectedRange(rangeIndex+1)==false) continue;
					//get the upper and lower limits for reporting 
	                sampleSize = local.MtrMode == 0 /*AVERAGE*/? local.NoOfTrigger : ( local.MtrMode == 1 /*ACQUIRE*/? SampleSize*local.NoOfTrigger : SampleSize);
					meterNoiseLowerLimit =  meterNoiseLowerLimitArray[rangeIndex];
					meterNoiseUpperLimit =  meterNoiseUpperLimitArray[rangeIndex];
					meterOffsetLowerLimit =  meterOffsetLowerLimitArray[rangeIndex];
					meterOffsetUpperLimit =  meterOffsetUpperLimitArray[rangeIndex];
		
					//set DCTM measure range
					pDctmDriver->SetDCMsrRange (slotNum, chanNum, rangeValueArray[rangeIndex]);
					sprintf(rangeString, "The Meter Measure Range is set to %s", rangeStringArray[rangeIndex]);
					//pDlog->BreakWhenSelected(rangeString);

					//Acquire Mode
					//set the sampling parameters 
					beforeDelay = local.DelaybforeSample;
					average = SampleSize;      
					noofAverages = local.NoOfTrigger == 0 ? 1 : local.NoOfTrigger;
					betweenDelay = (average+beforeDelay)*1.04;
					sampleWait=int(betweenDelay*noofAverages * 1.04);
					beforeDelay = beforeDelay * 1e-6;  
					betweenDelay = betweenDelay * 1e-6;

					pDctmDriver->SetDCMsrCapture (slotNum, chanNum, local.MtrMode==0?sampleSize:noofAverages, local.MtrMode==0? DCTM_DMSR_CAPTURE_MODE_AVERAGE:DCTM_DMSR_CAPTURE_MODE_ACQUIRE,average,beforeDelay);    
					pDctmDriver->StartDCMsr(slotNum, chanNum, SYNCBUS_LINE_DISABLED, local.MtrMode==0?sampleSize:noofAverages,betweenDelay);//noofaverages here is no of triggers       
					StiIDriver::WaitWithSlotWrite(/*100*/1000, slotNum);
					pDctmDriver->GenerateDCSelfTestTriggers(slotNum,chanNum);

					pDctmDriver->ReadDCMsrCapture(slotNum, chanNum,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0],local.MtrMode==1 /*ACQUIRE*/?0.1:(sampleWait*1e-6));
					//differential Meter
					for (unsigned int n = 0;  n < sampleSize ;  n++)
						diffMeterArray[n] = highMeterArray[n] - lowMeterArray[n];

					//pDctmDriver->StopDCMsr(slotNum, chanNum);
					sprintf(rangeString," Data Read Back (Range %d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",rangeIndex+1,highMeterArray[0],lowMeterArray[0] );
					//pDlog->BreakWhenSelected(rangeString);


					//TODO add  PLOT enabled  in test tool 
					if (opvar.Enable_Noise_Plots == true)
					{
						//**********            for GNU plot     ************************
						sampleFreq = noofAverages == 1 ? 980000 : (980000/SampleSize);
						numOfPlots =8;

						sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
						plotNames[0]=(char*) "Ch 1 Hi Meter"; 
						plotNames[1]= (char*)"Ch 1 Lo Meter"; 
						plotNames[2]= (char*)"Ch 2 Hi Meter"; 
						plotNames[3]= (char*)"Ch 2 Lo Meter";
						plotNames[4]= (char*)"Ch 3 Hi Meter"; 
						plotNames[5]= (char*)"Ch 3 Lo Meter";
						plotNames[6]= (char*)"Ch 4 Hi Meter"; 
						plotNames[7]= (char*)"Ch 4 Lo Meter";    
						//differential Meter plot for 20mV and 100mV ranges
						diffPlotNames[0]= (char*)"Ch 1 Diff Meter 20mV";    
						diffPlotNames[1]= (char*)"Ch 1 Diff Meter 100mV";    
						diffPlotNames[2]= (char*)"Ch 2 Diff Meter 20mV";    
						diffPlotNames[3]= (char*)"Ch 2 Diff Meter 100mV";    
						diffPlotNames[4]= (char*)"Ch 3 Diff Meter 20mV";    
						diffPlotNames[5]= (char*)"Ch 3 Diff Meter 100mV";    
						diffPlotNames[6]= (char*)"Ch 4 Diff Meter 20mV";    
						diffPlotNames[7]= (char*)"Ch 4 Diff Meter 100mV";    
						//differential Meter plot for 200mV and 11V ranges
						diffPlotNames2[0]= (char*)"Ch 1 Diff Meter 200mV";    
						diffPlotNames2[1]= (char*)"Ch 1 Diff Meter 11V";    
						diffPlotNames2[2]= (char*)"Ch 2 Diff Meter 200mV";    
						diffPlotNames2[3]= (char*)"Ch 2 Diff Meter 11V";    
						diffPlotNames2[4]= (char*)"Ch 3 Diff Meter 200mV";    
						diffPlotNames2[5]= (char*)"Ch 3 Diff Meter 11V";    
						diffPlotNames2[6]= (char*)"Ch 4 Diff Meter 200mV";    
						diffPlotNames2[7]= (char*)"Ch 4 Diff Meter 11V";    

						for ( unsigned int n = 0;  n < sampleSize ;  n++ )
						{
							dataArray[n][0][rangeIndex][chanNum-1] =highMeterArray[n];
							dataArray[n][1][rangeIndex][chanNum-1] =lowMeterArray[n]; 

							diffDataArray[n][rangeIndex][chanNum-1] = diffMeterArray[n];
						}

						//20 mV Range
						if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 0))
						{
							for ( unsigned int n = 0;  n < sampleSize ;  n++ )
								for ( unsigned int m = 0;  m < 4 ;  m++ )
								{
									plotArray[n][m*2] = dataArray[n][0][0][m];
									plotArray[n][m*2+1] = dataArray[n][1][0][m];
								}
							sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
						}

						//100 mV Range
						if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 1))
						{
							for ( unsigned int n = 0;  n < sampleSize ;  n++ )
								for ( unsigned int m = 0;  m < 4 ;  m++ )
								{
									plotArray[n][m*2] = dataArray[n][0][1][m];
									plotArray[n][m*2+1] = dataArray[n][1][1][m];
								}
							sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
						}

						//200 mV Range
						if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 2))
						{
							for ( unsigned int n = 0;  n < sampleSize ;  n++ )
								for ( unsigned int m = 0;  m < 4 ;  m++ )
								{
									plotArray[n][m*2] = dataArray[n][0][2][m];
									plotArray[n][m*2+1] = dataArray[n][1][2][m];
								}
							sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
						}

						//11V Range
						if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 3))
						{
							for ( unsigned int n = 0;  n < sampleSize ;  n++ )
								for ( unsigned int m = 0;  m < 4 ;  m++ )
								{
									plotArray[n][m*2] = dataArray[n][0][3][m];
									plotArray[n][m*2+1] = dataArray[n][1][3][m];

									// 20mV and 100mV
									diffPlotArray[n][m*2] = diffDataArray[n][0][m];
									diffPlotArray[n][m*2+1] = diffDataArray[n][1][m];
									// 200mV and 11V
									diffPlotArray2[n][m*2] = diffDataArray[n][2][m];
									diffPlotArray2[n][m*2+1] = diffDataArray[n][3][m];
								}
							sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							// Differential Meter Plot
							sprintf(plotTitle, "Differential Meter Noise %s. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",sampleFreq,sampleSize);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,diffPlotNames,diffPlotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							pPlot->PlotFFTData(true,true,fileName,plotTitle,diffPlotNames2,diffPlotArray2,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
						}

					}//end if plot mode

					//get the peak to peak noise
					highMeterPKNoise = ArrayPeak_to_Peak(&highMeterArray[0],sampleSize);
					lowMeterPKNoise = ArrayPeak_to_Peak(&lowMeterArray[0],sampleSize);
					sprintf(rangeString, " Peak Noise (Range %d)\n High Meter Peak Noise = %lfV \n Low Meter Peak Noise = %lfV",rangeIndex+1,highMeterPKNoise,lowMeterPKNoise );
					//pDlog->BreakWhenSelected(rangeString);

					//remove the DC from array and return average and ac arrays
					highMeterAverage=ArrayRemoveDC(&highMeterArray[0],sampleSize);
					lowMeterAverage=ArrayRemoveDC(&lowMeterArray[0],sampleSize);
					diffMeterAverage=ArrayRemoveDC(&diffMeterArray[0],sampleSize);
					sprintf(rangeString," Average (Range %d)\n High Meter Average = %lfV \n Low Meter Average = %lfV \n Diff Meter Average = %lfV",rangeIndex+1,highMeterAverage,lowMeterAverage, diffMeterAverage);
					//pDlog->BreakWhenSelected(rangeString);

					//get the rms noise and noise density
					highMeterRMSNoise=ArrayRMS(&highMeterArray[0],sampleSize);
					highMeterNoiseDensity = highMeterRMSNoise/sqrt((double)200000);

					lowMeterRMSNoise=ArrayRMS(&lowMeterArray[0],sampleSize);
					lowMeterNoiseDensity  = lowMeterRMSNoise/sqrt((double)200000);      

					diffMeterRMSNoise=ArrayRMS(&diffMeterArray[0],sampleSize);
					diffMeterNoiseDensity  = diffMeterRMSNoise/sqrt((double)200000);

					sprintf(rangeString, " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n Low Meter RMS Noise = %lfV",rangeIndex+1,highMeterRMSNoise,lowMeterRMSNoise );
					//pDlog->BreakWhenSelected(rangeString);

					// High Meter Noise -------------------1----------------------
					sprintf(parameterString, "Noise,%s,RMS,High,DC,Meter", (filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					parameterRangeNum=rangeIndex+1;
					pDlog->DefineParameter( (char*)"DM_NH", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");

					// Dlog the data
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;

					// High Meter Noise Density -----------1----------------------
					sprintf(parameterString,"Noise Density,High,DC,Meter");
					// Dlog the data
					pDlog->DefineParameter( (char*)"DM_NDH", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterNoiseDensity, FloatFormat); 
					rtnBool &= dlgBool;

					// Low Metre Noise -------------------2----------------------
					sprintf(parameterString,"Noise,%s,RMS,Low,DC,Meter", (filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					pDlog->DefineParameter( (char*)"DM_NL", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
					// Dlog Parameter
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterRMSNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;

					// Low Meter Noise Density -----------2----------------------
					sprintf(parameterString,"Noise Density,Low,DC,Meter");
					// Dlog the data
					pDlog->DefineParameter( (char*)"DM_NDL", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterNoiseDensity, FloatFormat); 
					rtnBool &= dlgBool;

					// Differential Meter Noise -------------------3----------------------
					sprintf(parameterString,"Noise,%s,RMS,Diff,DC,Meter", (filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					pDlog->DefineParameter( (char*)"DM_ND", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
					// Dlog Parameter
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( diffMeterRMSNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;

					// Differential Meter Noise Density -----------2----------------------
					sprintf(parameterString,"Noise Density,Diff,DC,Meter");
					// Dlog the data
					pDlog->DefineParameter( (char*)"DM_NDD", parameterRangeNum, meterNoiseTarget, (char*)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char*)"DiagSignalName1");
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( diffMeterNoiseDensity, FloatFormat); 
					rtnBool &= dlgBool;

					// High Meter Offset -------------------3----------------------
					sprintf(parameterString,"Offset,%s,High,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					pDlog->DefineParameter( (char*)"DM_OH", parameterRangeNum, meterOffsetTarget, (char*)"V", between, meterOffsetLowerLimit, meterOffsetUpperLimit,parameterString, (char*)"DiagSignalName1");
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterAverage, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;

					// Low Meter Offset -------------------4----------------------
					sprintf(parameterString,"Offset,%s,Low,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					pDlog->DefineParameter( (char*)"DM_OL", parameterRangeNum, meterOffsetTarget, (char*)"V", between, meterOffsetLowerLimit, meterOffsetUpperLimit,parameterString, (char*)"DiagSignalName1");
					// Dlog Parameter
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( lowMeterAverage, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;

					//from meter spec sheet
					meterOffset = highMeterAverage+lowMeterAverage;
					// Low Meter Offset -------------------5----------------------
					sprintf(parameterString,"Offset,%s,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
					pDlog->DefineParameter( (char*)"DM_O", parameterRangeNum, meterOffsetTarget, (char*)"V", between, meterOffsetLowerLimit, meterOffsetUpperLimit,parameterString, (char*)"DiagSignalName1");
					// Dlog Parameter
					dlgBool = pDlog->DataLogParameterAndBreakOnFail( meterOffset, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
					rtnBool &= dlgBool;


					/****************************************************************************/
					/*****************          Low frequency noise      ************************/
					/****************************************************************************/

					if (opvar.Enable_Low_Frequency_Noise_Test == true)
					{ 
						//set the sampling parameters 
						beforeDelay =10;    
						average =48990;      
   
						noofAverages=256;     
						betweenDelay = (average+beforeDelay)*1.04;
						sampleSize=noofAverages;
						sampleWait=int(betweenDelay*noofAverages * 1.04);
						beforeDelay = beforeDelay * 1e-6;  
						betweenDelay = betweenDelay * 1e-6;

						pDctmDriver->SetDCMsrCapture (slotNum, chanNum, noofAverages, DCTM_DMSR_CAPTURE_MODE_AVERAGE,average,beforeDelay);    
						pDctmDriver->StartDCMsr(slotNum, chanNum, SYNCBUS_LINE_DISABLED,noofAverages,betweenDelay);//noofaverages here is no of triggers       
						StiIDriver::WaitWithSlotWrite(100, slotNum);
						pDctmDriver->GenerateDCSelfTestTriggers(slotNum,chanNum);

						//if Not Simulated
						//if ( IsTesterSimulated==false )
						pDctmDriver->ReadDCMsrCapture(slotNum, chanNum,&highMeterArray[0],&lowMeterArray[0],&sourceValRet[0],15);

						//differential Meter
						for (unsigned int n = 0;  n < sampleSize ;  n++)
							diffMeterArray[n] = highMeterArray[n] - lowMeterArray[n];
 
						sprintf(rangeString," Data Read Back (Range %d)\n High Meter Array[0] = %lfV \n Low Meter Array[0] = %lfV",rangeIndex+1,highMeterArray[0],lowMeterArray[0] );
						//pDlog->BreakWhenSelected(rangeString);

     
						//**********            for GNU plot     ************************

						if (opvar.Enable_Noise_Plots == true)
						{
							sampleFreq = 20;  
							numOfPlots =8;
							result = pDctmDriver -> ReadEEPromHeader(slotNum, eeprom);
							eepromString = eeprom.GetSerialNumber();
							sprintf(plotTitle, "Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);

							plotNames[0]= (char*)"Ch 1 Hi Meter"; 
							plotNames[1]= (char*)"Ch 1 Lo Meter"; 
							plotNames[2]= (char*)"Ch 2 Hi Meter"; 
							plotNames[3]= (char*)"Ch 2 Lo Meter";
							plotNames[4]= (char*)"Ch 3 Hi Meter"; 
							plotNames[5]= (char*)"Ch 3 Lo Meter";
							plotNames[6]= (char*)"Ch 4 Hi Meter"; 
							plotNames[7]= (char*)"Ch 4 Lo Meter";    
							//differential Meter plot for 20mV and 100mV ranges
							diffPlotNames[0]= (char*)"Ch 1 Diff Meter 20mV";    
							diffPlotNames[1]= (char*)"Ch 1 Diff Meter 100mV";    
							diffPlotNames[2]= (char*)"Ch 2 Diff Meter 20mV";    
							diffPlotNames[3]= (char*)"Ch 2 Diff Meter 100mV";    
							diffPlotNames[4]= (char*)"Ch 3 Diff Meter 20mV";    
							diffPlotNames[5]= (char*)"Ch 3 Diff Meter 100mV";    
							diffPlotNames[6]= (char*)"Ch 4 Diff Meter 20mV";    
							diffPlotNames[7]= (char*)"Ch 4 Diff Meter 100mV";    
							//differential Meter plot for 200mV and 11V ranges
							diffPlotNames2[0]= (char*)"Ch 1 Diff Meter 200mV";    
							diffPlotNames2[1]= (char*)"Ch 1 Diff Meter 11V";    
							diffPlotNames2[2]= (char*)"Ch 2 Diff Meter 200mV";    
							diffPlotNames2[3]= (char*)"Ch 2 Diff Meter 11V";    
							diffPlotNames2[4]= (char*)"Ch 3 Diff Meter 200mV";    
							diffPlotNames2[5]= (char*)"Ch 3 Diff Meter 11V";    
							diffPlotNames2[6]= (char*)"Ch 4 Diff Meter 200mV";    
							diffPlotNames2[7]= (char*)"Ch 4 Diff Meter 11V";

							for ( unsigned int n = 0;  n < sampleSize ;  n++ )
							{
								dataArrayLowFreq[n][0][rangeIndex][chanNum-1] =highMeterArray[n];
								dataArrayLowFreq[n][1][rangeIndex][chanNum-1] =lowMeterArray[n]; 

								diffDataArrayLowFreq[n][rangeIndex][chanNum-1] = diffMeterArray[n];
							}
    
							//20 mV Range
							if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 0))
							{  
								for ( unsigned int n = 0;  n < sampleSize ;  n++ )            
									for ( unsigned int m = 0;  m < 4 ;  m++ )
									{
										plotArray[n][m*2] = dataArrayLowFreq[n][0][0][m];
										plotArray[n][m*2+1] = dataArrayLowFreq[n][1][0][m];
									}
								sprintf(plotTitle, "Low-Freq Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							}

							//100 mV Range
							if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 1))
							{  
								for ( unsigned int n = 0;  n < sampleSize ;  n++ )            
									for ( unsigned int m = 0;  m < 4 ;  m++ )
									{
										plotArray[n][m*2] = dataArrayLowFreq[n][0][1][m];
										plotArray[n][m*2+1] = dataArrayLowFreq[n][1][1][m];
									}
								sprintf(plotTitle, "Low-Freq Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							}

							//200 mV Range
							if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 2))
							{  
								for ( unsigned int n = 0;  n < sampleSize ;  n++ )             
									for ( unsigned int m = 0;  m < 4 ;  m++ )
									{
										plotArray[n][m*2] = dataArrayLowFreq[n][0][2][m];
										plotArray[n][m*2+1] = dataArrayLowFreq[n][1][2][m];
									}
								sprintf(plotTitle, "Low-Freq Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							}

							//11V Range
							if ((opvar.SlotNums == 0) && (chanNum ==4) && (rangeIndex == 3))
							{  
								for ( unsigned int n = 0;  n < sampleSize ;  n++ )            
									for ( unsigned int m = 0;  m < 4 ;  m++ )
									{
										plotArray[n][m*2] = dataArrayLowFreq[n][0][3][m];
										plotArray[n][m*2+1] = dataArrayLowFreq[n][1][3][m];
										// 20mV and 100mV
										diffPlotArray[n][m*2] = diffDataArrayLowFreq[n][0][m];
										diffPlotArray[n][m*2+1] = diffDataArrayLowFreq[n][1][m];
										// 200mV and 11V
										diffPlotArray2[n][m*2] = diffDataArrayLowFreq[n][2][m];
										diffPlotArray2[n][m*2+1] = diffDataArrayLowFreq[n][3][m];
									}
								sprintf(plotTitle, "Low-Freq Meter Noise %s. Board S/N : %d. %s. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",rangeStringArray[rangeIndex],sampleFreq,sampleSize);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,plotNames,plotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
								// Differential Meter Plot
								sprintf(plotTitle, "Low-Freq Diff Meter Noise %s. Board S/N : %d. %s. Sampling Rate:%dHz. # of Samples:%d", local.Meter_to_DUT_Path == 0?"SPIO":"BKPL", BoardSerialNum,filter_choice==dctm_char_tests::LOWPASS_200kHz?"200KHZ":"BYPASS",sampleFreq,sampleSize);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,diffPlotNames,diffPlotArray,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
								pPlot->PlotFFTData(true,true,fileName,plotTitle,diffPlotNames2,diffPlotArray2,numOfPlots,sampleSize,sampleFreq,local.Plot_xMin,local.Plot_xMax,local.Plot_yMin,local.Plot_yMax,local.ScaleX,local.ScaleY);
							}
						}//end of enabled plot
      

						//get the peak to peak noise
						highMeterPKNoise = ArrayPeak_to_Peak(&highMeterArray[0],sampleSize);
						lowMeterPKNoise = ArrayPeak_to_Peak(&lowMeterArray[0],sampleSize);
						diffMeterPKNoise =  ArrayPeak_to_Peak(&diffMeterArray[0],sampleSize);
						sprintf(rangeString, " Peak Noise (Range %d)\n High Meter Peak Noise = %lfV \n Low Meter Peak Noise = %lfV",rangeIndex+1,highMeterPKNoise,lowMeterPKNoise );
						//pDlog->BreakWhenSelected(rangeString);

						//remove the DC from array and return average and ac arrays
						highMeterAverage=ArrayRemoveDC(&highMeterArray[0],sampleSize);
						lowMeterAverage=ArrayRemoveDC(&lowMeterArray[0],sampleSize);
						sprintf(rangeString, " Average (Range %d)\n High Meter Average = %lfV \n Low Meter Average = %lfV",rangeIndex+1,highMeterAverage,lowMeterAverage );
						//pDlog->BreakWhenSelected(rangeString);

						//get the rms noise
						highMeterRMSNoise=ArrayRMS(&highMeterArray[0],sampleSize);
						lowMeterRMSNoise=ArrayRMS(&lowMeterArray[0],sampleSize);
						sprintf(rangeString, " RMS Noise (Range %d)\n High Meter RMS Noise = %lfV \n High Meter RMS Noise = %lfV",rangeIndex+1,highMeterRMSNoise,lowMeterRMSNoise );
						//pDlog->BreakWhenSelected(rangeString);
   
						meterNoiseLowerLimit = -0.000015;
						meterNoiseUpperLimit = 0.000015;

						// High Meter Low Frequency Noise -------------------6----------------------
						//Prepare the Name
						//sprintf(parameterString, "Noise,%s,RMS,Low Freq,High,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
						sprintf(parameterString, "Noise,%s,PkToPk,Low Freq,High,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
						pDlog->DefineParameter( (char *)"DMNHFL", parameterRangeNum, meterNoiseTarget, (char *)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char *)"DiagSignalName1");
    
						// Dlog the data
						//dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterRMSNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
						dlgBool = pDlog->DataLogParameterAndBreakOnFail( highMeterPKNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
						rtnBool &= dlgBool;

						// Low Metre Low Frequency Noise -------------------7----------------------
						//Prepare the Name
						//sprintf(parameterString, "Noise,%s,RMS,Low Freq,Low,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
						sprintf(parameterString, "Noise,%s,PkToPk,Low Freq,Low,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
						pDlog->DefineParameter( (char *)"DMNLFL", parameterRangeNum, meterNoiseTarget, (char *)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char *)"DiagSignalName1");
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail(lowMeterPKNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
						rtnBool &= dlgBool;

						// Diff Metre Frequency Noise -------------------7----------------------
						sprintf(parameterString, "Noise,%s,PkToPk,Low Freq,Diff,DC,Meter",(filter_choice == dctm_char_tests::LOWPASS_200kHz)?"200KHZ":"BYPASS"); 
						pDlog->DefineParameter( (char *)"DMNDFL", parameterRangeNum, meterNoiseTarget, (char *)"V", between, meterNoiseLowerLimit, meterNoiseUpperLimit,parameterString, (char *)"DiagSignalName1");
						// Dlog Parameter
						dlgBool = pDlog->DataLogParameterAndBreakOnFail(diffMeterPKNoise, FloatFormat); // DecimalFormat, HexFormat, FloatFormat or EngNotFormat
						rtnBool &= dlgBool;


					} //End of low frequency test
					// Check each time through the loop to determine if the user has pressed Reset
					if ( HasUserRequestedReset()==true ) break;
				}//end for DC measure ranges

				//pDctmDriver->SetDefault(slotNum, chanNum,DCTM_STAGE_DC);

			} //  end of for (channel)
		} // end of for (filter_choice)
	} // end of for (slot)
	if ( local.debugCode) pDctmDriver->SetDebug(DCTM_DEBUG_OFF);

	if (pDlog != NULL)
		delete (pDlog);
	if (pPlot != NULL)
      delete (pPlot);	
	//return( rtnBool );
}

// Local Variables:
// c-file-style: "Ellemtel"
// mode: c++
// End:
