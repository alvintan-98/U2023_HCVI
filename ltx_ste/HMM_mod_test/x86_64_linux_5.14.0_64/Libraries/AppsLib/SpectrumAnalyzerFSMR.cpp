/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"
//#include "TestExecApi.h"

// swapped the following two GPIB control techniques
//#include "..\InstrumentToGpib\InstrumentToGpib.h"
#include "GpibIDriver.h"  
#include "IDriver.h"
#include "SpectrumAnalyzer.h"
#include <math.h>


//-----------------------------------------------------------------------------
// Spectrum Analyzer Inventory, 
//-----------------------------------------------------------------------------  
BoolS GpibInit()
{
   Gpib0Init();
   BoolS Isgpib = Gpib0Present();
   return Isgpib;
}
STISTATUS Spectrum_analyzer_inventory(int gpibAddr, char* name)
{
    
    //E4401B Spectrum analyzer must be on the User Gpib Bus (not the System GPIB Bus)
    // The gpib driver must be loaded.
    STISTATUS status = GpibTalk(gpibAddr, "*IDN?");
    if (status != STISTATUS_OK) return status;

    char buf[256];
    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    printf("Device at address %u is: %s\n", gpibAddr, buf);
 
    status = Reset_spectrum_analyzer(gpibAddr);
    return status;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_center_freq (int gpibAddr, double CenterFreq)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:CENT %16.4f", CenterFreq); //frequency in Hz
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(1);
    return status;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Reset_spectrum_analyzer(int gpibAddr)
{
    STISTATUS status = GpibTalk(gpibAddr, "*RST");
    return status;
}

//-----------------------------------------------------------------------------
// Gpib set set Start and Stop Frequency, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_freq_range(int gpibAddr, double StartFreq, double StopFreq)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:STAR %16.4f", StartFreq);
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":SENS:FREQ:STOP %16.4f", StopFreq);
    status = GpibTalk(gpibAddr, buf);

    return status;
}

//-----------------------------------------------------------------------------
// Gpib set set Frequency Spac, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_freq_span(int gpibAddr, double FreqSpan)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:SPAN %16.4f", FreqSpan); 
    STISTATUS status = GpibTalk(gpibAddr, buf);

    return status;
}
//-----------------------------------------------------------------------------
// Gpib set set Ref level, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel)
{
    char buf[256];
    sprintf(buf, ":DISP:WIND:TRAC:Y:RLEV %6.3f", RefLevel);
    STISTATUS status = GpibTalk(gpibAddr, buf);

    return status;
}

//-----------------------------------------------------------------------------
// Gpib get Thd and harmonics, with address , 
//-----------------------------------------------------------------------------
STISTATUS Put_spectrum_thd_to(int gpibAddr, double* thd, double* harmonics)
{
    char buf[256];
    sprintf(buf, ";SENS:CONF:HARM ");
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ";SENS:HARM:AVER:STAT OFF "); //set average off
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
      
    sprintf(buf, ":SENE:HARM:SWE:STAT ON "); //10ms sweep for each harmonic
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
        
    sprintf(buf, ":SENS:HARM:NUMB 7 "); //THD up to 5 harmonics
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
           
    sprintf(buf, ":READ:HARM:DIST? "); //issue comand to read THD
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
              
    //get THD in percent
    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    double thd_percent = atof(buf);
    if (thd_percent != 0.0)
    {
        thd_percent *= 0.01;
        thd[0] = 20.0 * log10(thd_percent);
    }

    sprintf(buf, ":FETC:HARM:AMPL:ALL? "); //issue comand to read all harmonics
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    status = Reset_spectrum_analyzer(gpibAddr);
    if (status != STISTATUS_OK) return status;
	
    //extract fundmental and harmonics from string
    int length = strlen(buf);
    char* array[50];
  	
    array[0] = strtok(buf, ",");
    harmonics[0] = atof(array[0]); 

    for (int loop = 1; loop < length; loop++)
    {
        array[loop] = strtok(NULL,",");
        if (array[loop] == NULL) break;
        harmonics[loop] = atof(array[loop]); 
    }
    return status;
}

//-----------------------------------------------------------------------------
// Gpib get noise level and max peak, with address , 
//-----------------------------------------------------------------------------
STISTATUS Put_spectrum_noise_to(int gpibAddr, double* noiseLevel, double* maxPeak)
{
    char buf[256];
    sprintf(buf, ":INIT:CONT 0 ");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");         //take a sweep a wait for sweep completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:MAX ");         //perform a peak search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    maxPeak[0] = atof(buf); 

//find MIN of amplitude    
    sprintf(buf, ":CALC:MARK:MIN ");         //perform a peak search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
       
    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    double minPeak = atof(buf); 

    sprintf(buf, ":CALC:MARK:MODE DELT ");   //set analyzer to active delta marker
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:X 1.25E+6 ");   //set delta marker to 1MHz
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:FUNC NOIS ");   //active noise marker function
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");         //trigger sweept & wait for completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    noiseLevel[0] = atof(buf); 

    status = Reset_spectrum_analyzer(gpibAddr);

    return status; 
}    

//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
STISTATUS Read_max_level_from_spectrum(int gpibAddr, double* maxLevel, double Freq)
{
    double StartFreq = Freq - Freq/4;
    double StopFreq  = Freq + Freq/4;
    double SpanFreq  = 50e3;
    //Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    //Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
    Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
    char buf[256];
    sprintf(buf, ":INIT:CONT 0 ");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(800);

    sprintf(buf, ":UNIT:POW DBM ");     //set units to dBm
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM:*WAI ");     //wait for sweep completion
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
   
    sprintf(buf, ":CALC:MARK:MAX ");     //perform a max search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
   
    StiIDriver::WaitmSec(30);

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(30);

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(30);

    maxLevel[0] = atof(buf); 

    sprintf(buf, ":INIT:CONT ON ");       //turn back sweep
    status = GpibTalk(gpibAddr, buf);

    return status;
}


//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
FloatS Get_Max_Level(IntS gpibAddr, FloatS Freq)
{
    double StartFreq = Freq - Freq/4;
    double StopFreq  = Freq + Freq/4;
    double SpanFreq  = 50e3;

	FloatS  Max_Level = -300.0;
    //Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    //Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
    //Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
    char buf[256];
    sprintf(buf, ":INIT:CONT 0 ");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(1);

    sprintf(buf, ":UNIT:POW DBM ");     //set units to dBm
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    sprintf(buf, ":INIT:IMM");
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

	GpibTalk(gpibAddr, "*OPC?");
	StiIDriver::WaitmSec(1);
	GpibListen(gpibAddr, buf, 255);   //uses read to wait

    sprintf(buf, ":CALC:MARK:MAX ");     //perform a max search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
   
    StiIDriver::WaitmSec(1);

    sprintf(buf, ":CALC:MARK:Y? ");          //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(1);

    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;

    StiIDriver::WaitmSec(1);

    Max_Level = atof(buf); 

    return Max_Level;
}

void Spec_Freq_Span(IntS gpibAddr, FloatS FreqSpan)
{
    Set_spectrum_analyzer_freq_span(gpibAddr, FreqSpan);
}
