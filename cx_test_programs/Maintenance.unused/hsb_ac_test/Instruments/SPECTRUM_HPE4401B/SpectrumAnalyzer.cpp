/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"
//#include "TestExecApi.h"
#include "..\InstrumentToGpib\InstrumentToGpib.h"
#include "SpectrumAnalyzer.h"
#include <math.h>

//-----------------------------------------------------------------------------
// Spectrum Analyzer Inventory, 
//-----------------------------------------------------------------------------  
BOOL Spectrum_analyzer_inventory(int gpibAddr, char *name)
{
//  Return TRUE is a HP E4401B Spectrum analyzer is present on the
//  User GPIB bus, else return FALSE.
    char readString[GPIB_LENGTH];
    char buff[128]				;
	BOOL status           = TRUE;
	BOOL sa_list		  = TRUE;
    int  string_pos       = 0;
	int  bytes			  = 44;
    //E4401B Spectrum analyzer must be on the User Gpib Bus (not the System GPIB Bus)
    // The gpib driver must be loaded.
    sprintf(buff, "*IDN?");
    status = InstrumentWriteGpib(gpibAddr, buff, 0);
	//status = status & (InstrumentReadGpib(gpibAddr, readString, bytes));

    if (strcmp(name, readString) != 0)
       sa_list = FALSE;
    
	status = status & sa_list ;
	status = status & Reset_spectrum_analyzer (gpibAddr); //JUST AD IN 05/22/2006
    return (status) ;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
BOOL Set_spectrum_analyzer_center_freq (int gpibAddr, double CenterFreq)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	int bytes = 0;
    sprintf(buff, ":SENS:FREQ:CENT %16.4f", CenterFreq); //frequency in Hz
    status = InstrumentWriteGpib(gpibAddr, buff, bytes);
    status = status & InstrumentWaitGpib(gpibAddr, 5.0);
	return status;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
BOOL Reset_spectrum_analyzer (int gpibAddr)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	int bytes = 0;
    sprintf(buff,"*RST");                //reset analyzer 
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	return status;
}

//-----------------------------------------------------------------------------
// Gpib set set Start and Stop Frequency, with address , 
//-----------------------------------------------------------------------------
BOOL Set_spectrum_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	int bytes = 0;
    
    sprintf(buff, ":SENS:FREQ:STAR %16.4f", StartFreq);
    status = InstrumentWriteGpib(gpibAddr, buff, bytes);
    
    sprintf(buff, ":SENS:FREQ:STOP %16.4f", StopFreq);
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
	return status;
}   

//-----------------------------------------------------------------------------
// Gpib set set Frequency Spac, with address , 
//-----------------------------------------------------------------------------
BOOL Set_spectrum_analyzer_freq_span (int gpibAddr, double FreqSpan)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	int bytes = 0;
    
    sprintf(buff, ":SENS:FREQ:SPAN %16.4f", FreqSpan); 
	status = InstrumentWriteGpib(gpibAddr, buff, bytes);    
 return status;
}
//-----------------------------------------------------------------------------
// Gpib set set Ref level, with address , 
//-----------------------------------------------------------------------------
BOOL Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel)
{    
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	int bytes = 0;
	sprintf(buff, ":DISP:WIND:TRAC:Y:RLEV %6.3f", RefLevel);
	status = InstrumentWriteGpib(gpibAddr, buff, bytes);
 return status;
}

//-----------------------------------------------------------------------------
// Gpib get Thd and harmonics, with address , 
//-----------------------------------------------------------------------------
BOOL Put_spectrum_thd_to(int gpibAddr, double *thd, double *harmonics)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	char readString[GPIB_LENGTH];
	int maxLength = GPIB_LENGTH;
	int bytes = 0;
    double  thd_percent;
      
    sprintf(buff,";SENS:CONF:HARM ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
   
    sprintf(buff,";SENS:HARM:AVER:STAT OFF ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));	//set average off
       
    sprintf(buff,":SENE:HARM:SWE:STAT ON ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));	//10ms sweep for each harmonic
        
    sprintf(buff,":SENS:HARM:NUMB 7 ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));	//THD up to 5 harmonics
   
    sprintf(buff,":READ:HARM:DIST? ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));	//issue comand to read THD
   
    //get THD in percent
	status = status & (InstrumentReadGpib(gpibAddr, readString, maxLength));
	thd_percent = atof(readString);
  
    if(thd_percent != 0.0)
	{
     thd_percent = thd_percent *0.01;
	 thd[0] = 20.0 * log10(thd_percent);
    }
    sprintf(buff,":FETC:HARM:AMPL:ALL? ");
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));	//issue comand to read all harmonics
    status = status & (InstrumentReadGpib(gpibAddr, readString, maxLength)); 

    sprintf(buff,"*RST");                //reset analyzer 
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	
	//extract fundmental and harmonics from string
	int length = strlen(readString);
    char *array[50];
    int loop;
  	char* l;
	array[0]=strtok_r(readString,",", &l);
  	harmonics[0] = atof(array[0]); 
    
	for(loop=1;loop<length;loop++)
    {
        array[loop]=strtok_r(NULL,",", &l);
        if(array[loop]==NULL)
        break;
		harmonics[loop] = atof(array[loop]); 
    }
 return status;
}

//-----------------------------------------------------------------------------
// Gpib get noise level and max peak, with address , 
//-----------------------------------------------------------------------------
BOOL Put_spectrum_noise_to (int gpibAddr, double *noiseLevel, double *maxPeak)
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	char readString[GPIB_LENGTH];
	int maxLength = GPIB_LENGTH;
    int bytes = 0;
	double minPeak;

    sprintf(buff,":INIT:CONT 0 ");           //set analyzer in single sweep
	status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));    
    
    sprintf(buff,":INIT:IMM:*WAI ");         //take a sweep a wait for sweep completion
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
        
    sprintf(buff,":CALC:MARK:MAX ");         //perform a peak search
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
        
    sprintf(buff,":CALC:MARK:Y? ");          //querry delta amplitude from analyzer
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
    status = status & (InstrumentReadGpib(gpibAddr, readString, maxLength)); 
    maxPeak[0] = atof(readString); 

//find MIN of amplitude    
    sprintf(buff,":CALC:MARK:MIN ");         //perform a peak search
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
       
    sprintf(buff,":CALC:MARK:Y? ");          //querry delta amplitude from analyzer
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
 	status = status & (InstrumentReadGpib(gpibAddr, readString, maxLength)); 
    minPeak = atof(readString); 

    sprintf(buff,":CALC:MARK:MODE DELT ");   //set analyzer to active delta marker
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
    
    sprintf(buff,":CALC:MARK:X 1.25E+6 ");   //set delta marker to 1MHz
	status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));

    sprintf(buff,":CALC:MARK:FUNC NOIS ");   //active noise marker function
	status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));

    sprintf(buff,":INIT:IMM:*WAI ");         //trigger sweept & wait for completion
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
	
    sprintf(buff,":CALC:MARK:Y? ");          //querry delta amplitude from analyzer
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
    status = status & (InstrumentReadGpib(gpibAddr, readString, maxLength)); 
    noiseLevel[0] = atof(readString); 
    
    sprintf(buff,"*RST ");				    //reset analyzer 
    status = status & (InstrumentWriteGpib(gpibAddr, buff, bytes));
 return status; 
}    

//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
BOOL Read_max_level_from_spectrum(int gpibAddr, double *maxLevel, double Freq)
{
	BOOL status = TRUE;
	char buff[GPIB_LENGTH];
	char readString[GPIB_LENGTH];
	int maxLength = GPIB_LENGTH;
	int bytes = 0;
	double StartFreq = Freq - Freq/4;
    double StopFreq  = Freq + Freq/4;
    double SpanFreq  = 50e3;
    //Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    //Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
    Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
    sprintf(buff,":INIT:CONT 0 ");       //do single sweep
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	InstrumentWaitmSec(800);//tester->WaitmSec(800); 
    sprintf(buff,":UNIT:POW DBM ");     //wait for sweep completion
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
    
    sprintf(buff,":INIT:IMM:*WAI ");     //wait for sweep completion
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
   
    sprintf(buff,":CALC:MARK:MAX ");     //perform a max search
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	InstrumentWaitmSec(30);//tester->WaitmSec(30);
    sprintf(buff,":CALC:MARK:Y? ");      //read marker amplitude 
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	InstrumentWaitmSec(30);//tester->WaitmSec(30);	
	status = status | (InstrumentReadGpib(gpibAddr, readString, maxLength));//get data from spectrum 
	InstrumentWaitmSec(30);//tester->WaitmSec(20);
	maxLevel[0] = atof(readString); 
  
    sprintf(buff,":INIT:CONT ON ");       //turn back sweep
    status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));
	//sprintf(buff,"*RST");                //reset analyzer 
    //status = status | (InstrumentWriteGpib(gpibAddr, buff, bytes));

 return status;
}

