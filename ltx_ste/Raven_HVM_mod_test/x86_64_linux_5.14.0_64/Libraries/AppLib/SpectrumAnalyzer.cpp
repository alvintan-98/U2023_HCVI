/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved 
 */
//#include "StdAfx.h"
//#include "TestExecApi.h"
//#include <Unison.h>
//#include <UnisonBIFs.h>
//#include <UnisonDiag.h>

#include "StdAfx.h"
#include "SpectrumAnalyzer.h"

// swapped the following two GPIB control techniques
//#include "..\InstrumentToGpib\InstrumentToGpib.h"
//#include "IDrivers/IDrivers/Gpib/GpibIDriver.h"
#include "GpibIDriver.h"  
#include "IDriver.h"
#include <stdlib.h>
#include <string>
#include <math.h>
#include <sstream>
#include <iostream>
#include <fstream>

using namespace std;
//-----------------------------------------------------------------------------
// Spectrum Analyzer Inventory, 
//-----------------------------------------------------------------------------  
BoolS GpibInit()
{
   Gpib0Init();
   BoolS Isgpib = Gpib0Present();
   BoolS remoteEn = true;
   GPIB.SetRemoteMode(remoteEn);
   //GPIB.Talk(gpibAddr, "*RST");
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
    TIME.Wait(1sec);
    status = Reset_spectrum_analyzer(gpibAddr);
    return status;
}

//-----------------------------------------------------------------------------
// Gpib set center Frequency with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_center_freq (int gpibAddr, double CenterFreq)
{
    char buf[256];
    sprintf(buf, ":SENS:FREQ:CENT %16.4fHz", CenterFreq); //frequency in Hz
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
    sprintf(buf, ":SENS:FREQ:SPAN %16.4fHz;*OPC?", FreqSpan); 
    STISTATUS status = GpibTalk(gpibAddr, buf);
    
    //GpibTalk(gpibAddr, "*OPC?");
	  //StiIDriver::WaitmSec(1);
	  //GpibListen(gpibAddr, buf, 255);   //uses read to wait

    return status;
}
//-----------------------------------------------------------------------------
// Gpib set set Ref level, with address , 
//-----------------------------------------------------------------------------
STISTATUS Set_spectrum_analyzer_ref_level (int gpibAddr, double RefLevel)
{
    char buf[256];
    sprintf(buf, ":DISP:WIND:TRAC:Y:RLEV %6.3fdBm", RefLevel);
    STISTATUS status = GpibTalk(gpibAddr, buf);
    TIME.Wait(50msec);   
    //GpibTalk(gpibAddr, "*WAI");
	  //GpibListen(gpibAddr, buf, 255);   //uses read to wait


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
    //double StartFreq = Freq - 0.05e3;
    //double StopFreq  = Freq + 0.05e3;
    double StartFreq = Freq - 1e6;
    double StopFreq  = Freq + 1e6;
    double SpanFreq  = 5.0e3;
    Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
//    Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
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
//-----------------------------------------------------

//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
STISTATUS Read_max_level_from_spectrum_Ref(int gpibAddr, double* maxLevel, double Freq, double RefLevel)
{
    double StartFreq = Freq - 0.05e3;
    double StopFreq  = Freq + 0.05e3;
    double SpanFreq  = 5.0e3;
    Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    Set_spectrum_analyzer_ref_level(gpibAddr, RefLevel);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
//    Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    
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
//-----------------------------------------------------
FloatS GetNoiseLevel(IntS gpibAddr, IntS MarkerNum)
{   
    char buf[256];
    FloatS noiseLevel = -999;
    //ReadNoiseMarker(gpibAddr, MarkerNum);
    int localmarker = MarkerNum; 
    sprintf(buf, ":CALC:MARK%d:FUNC:NOIS:RES?",localmarker);  
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    StiIDriver::WaitmSec(20);
    noiseLevel = atof(buf); 
    return noiseLevel;
}
//-----------------------------------------------------
FloatS GetPhaseNoiseLevel(IntS gpibAddr)
{   
    char buf[256];
    FloatS phasenoiseLevel = -999;
    //ReadPhaseNoiseMarker(gpibAddr);
    //int localmarker = MarkerNum; 
    sprintf(buf, ":CALC:DELT:FUNC:PNO:RES?");          
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    StiIDriver::WaitmSec(20);
    phasenoiseLevel = atof(buf); 
    return phasenoiseLevel;
}
//-----------------------------------------------------
STISTATUS SetMarkerPositon(IntS gpibAddr, IntS MarkerNum, FloatS MarkerFreq)
{   //set marker number and its position
    char buf[256];
    int localmarker = MarkerNum; 
    float localFreq = MarkerFreq;
    sprintf(buf, ":CALC:MARK%d:X %fHz",localmarker,localFreq );           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}  

//---------------------------------------------------
STISTATUS ReadNoiseMarker(IntS gpibAddr, IntS MarkerNum)
{   //read noise measurement result dBm/Hz
    char buf[256];
    int localmarker = MarkerNum; 
    sprintf(buf, ":CALC:MARK%d:FUNC:NOIS:RES?",localmarker);  
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
} 
//---------------------------------------------------
STISTATUS ReadPhaseNoiseMarker(IntS gpibAddr)
{   //read phase noise result display in dBc/Hz, 
    char buf[256];
    sprintf(buf, ":CALC:DELT:FUNC:PNO:RES?");           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
} 
//------------------------------------------------------
STISTATUS SetMarkerONOFF(IntS gpibAddr, StringS OnOffState)
{   //set delta market phase noise state ON or OFF
    char buf[256]; 
    string temp;
    if(OnOffState == "ON" || OnOffState == "On" || OnOffState == "on")
   	    sprintf(buf,":CALC:MARK:STAT ON");
  	else if(OnOffState == "OFF" || OnOffState == "Off" || OnOffState == "off")
        sprintf(buf,":CALC:MARK:STAT OFF");
    else 
        ;
    STISTATUS status = GpibTalk(gpibAddr, buf);
		 if (status != STISTATUS_OK) return status;
    return status;
}  

//------------------------------------------------------
STISTATUS SetDeltaMarkerONOFF(IntS gpibAddr, StringS OnOffState)
{   //set delta market phase noise state ON or OFF
    char buf[256]; 
    string temp;
    if(OnOffState == "ON" || OnOffState == "On" || OnOffState == "on")
   	    sprintf(buf,":CALC:DELT ON");
  	else if(OnOffState == "OFF" || OnOffState == "Off" || OnOffState == "off")
        sprintf(buf,":CALC:DELT OFF");
    else 
        ;
    STISTATUS status = GpibTalk(gpibAddr, buf);
		 if (status != STISTATUS_OK) return status;
    return status;
}  

//-----------------------------------------------------
STISTATUS SetNoiseMarkerONOFF(IntS gpibAddr, StringS OnOffState)
{   //set delta market phase noise state ON or OFF
    char buf[256]; 
    string temp;
    if(OnOffState == "ON" || OnOffState == "On" || OnOffState == "on")
   	    sprintf(buf, ":CALC:MARK:FUNC:NOIS ON");
  	else if(OnOffState == "OFF" || OnOffState == "Off" || OnOffState == "off")
        sprintf(buf, ":CALC:MARK:FUNC:NOIS OFF");
    else 
        ;
    STISTATUS status = GpibTalk(gpibAddr, buf);
		 if (status != STISTATUS_OK) return status;
    return status;
}  
//--------------------------------------------------
STISTATUS SetPhaseNoiseMarkerONOFF(IntS gpibAddr, StringS OnOffState)
{   //set delta market phase noise state ON or OFF
    char buf[256]; 
    string temp;
    if(OnOffState == "ON" || OnOffState == "On" || OnOffState == "on")
   	    sprintf(buf,":CALC:DELT:FUNC:PNO ON");
  	else if(OnOffState == "OFF" || OnOffState == "Off" || OnOffState == "off")
        sprintf(buf,":CALC:DELT:FUNC:PNO OFF");
    else 
        ;
    STISTATUS status = GpibTalk(gpibAddr, buf);
		 if (status != STISTATUS_OK) return status;
    return status;
}  

//-----------------------------------------------------
STISTATUS SetPhaseNoiseMarkerAuto(IntS gpibAddr)
{   //set phase noise marker auto
    char buf[256];
    sprintf(buf, "CALC:DELT:FUNC:PNO:AUTO");           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
} 
       
//-----------------------------------------------------
STISTATUS SetPhaseNoiseMarkerPeak(IntS gpibAddr)
{   //peak search phase noise marker
    char buf[256];
    sprintf(buf, "CALC:DELT:FUNC:FIX:RPO:MAX");           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}     
//-----------------------------------------------------
STISTATUS SetPhaseNoiseMarkerXPosition(IntS gpibAddr, FloatS MarkerFreq )
{   //set delta phase noise marker at X freq position in MHz
    char buf[256];
    float localFreq = MarkerFreq;
    sprintf(buf, "CALC:DELT:FUNC:FIX:RPO:X %f MHz",localFreq );           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}      
//-----------------------------------------------------
STISTATUS SetPhaseNoiseMarkerYPosition(IntS gpibAddr, FloatS ReferLevel )
{   //set delta phase noise marker at X freq position in MHz
    char buf[256];
    float localLevel = ReferLevel;
    sprintf(buf, "CALC:DELT:FUNC:FIX:RPO:Y %f DBM",localLevel );           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}                                      
//-----------------------------------------------------
STISTATUS SetMarkerDeltaMode(IntS gpibAddr)
{   //Set marker in Delta Mode
    char buf[256];
    sprintf(buf, "CALC:DELT:MODE");           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}  
//-----------------------------------------------------
STISTATUS SetMarkerDeltaState(IntS gpibAddr)
{   //Set Delta Marker state
    char buf[256];
    sprintf(buf, "CALC:DELT");           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
} 
//-----------------------------------------------------
STISTATUS SetMarkerDeltaPosition(IntS gpibAddr, IntS MarkerNum, FloatS MarkerFreq)
{   //Set delta marker position 
    char buf[256];
    int localmarker = MarkerNum;
    float localFreq = MarkerFreq;
    sprintf(buf, "CALC:DELT:X %fHz", localFreq);           //
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status; 
    return status;
}   

//-----------------------------------------------------
STISTATUS GpibStringCommand(IntS gpibAddr, StringS gpibInstruction)
{   //Set delta marker position 
    char buf[256];
    stringstream localCommand;
    localCommand.str("");
    localCommand << gpibInstruction << "';";
    STISTATUS status = GpibTalk(gpibAddr, localCommand.str().c_str());
    if (status != STISTATUS_OK) return status; 
    return status;
}                                                                                                                           
//-----------------------------------------------------------------------------
// Gpib get Max level and Frequency, with address , 
//-----------------------------------------------------------------------------
FloatS Get_Max_Level(IntS gpibAddr, FloatS Freq)
{
    double StartFreq = Freq - Freq/4;
    double StopFreq  = Freq + Freq/4;
    double SpanFreq  = 1.0e3;
    FloatS timDelay = 100msec;
	  char buf[256];
    sprintf(buf, ":INIT:CONT ON;*OPC?");           //set analyzer in single sweep
    STISTATUS status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(timDelay);  
    FloatS  Max_Level = -300.0;
    //Set_spectrum_analyzer_freq_range(gpibAddr, StartFreq, StopFreq);
    //Set_spectrum_analyzer_ref_level(gpibAddr, 20.0);      //20.0dBm
    Set_spectrum_analyzer_center_freq(gpibAddr, Freq);    //set CenterFreq
    Set_spectrum_analyzer_freq_span(gpibAddr, SpanFreq) ;    //set Span 300k
    TIME.Wait(timDelay);  
    //GpibTalk(gpibAddr, "*OPC?");
    sprintf(buf, ":UNIT:POW DBM;*OPC?");     //set units to dBm
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(timDelay);  
    sprintf(buf, ":INIT:CONT OFF;*OPC?");  
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(timDelay);  
    sprintf(buf, ":INIT:IMM");
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(timDelay);  
	  GpibTalk(gpibAddr, "*OPC?");
	  StiIDriver::WaitmSec(1);
	  //GpibListen(gpibAddr, buf, 255);   //uses read to wait
    TIME.Wait(timDelay);  
    sprintf(buf, ":CALC:MARK:MAX;*OPC?");     //perform a max search
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(5*timDelay);   //TIME.Wait(10*timDelay);    
    
    sprintf(buf, ":CALC:MARK:Y? ");   //query delta amplitude from analyzer
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(10*timDelay); //TIME.Wait(20*timDelay); 
   
    status = GpibListen(gpibAddr, buf, 255);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(timDelay);  
    Max_Level = atof(buf); 

    sprintf(buf, ":INIT:CONT ON;*OPC?");           //return analyzer in cont sweep
    status = GpibTalk(gpibAddr, buf);
    TIME.Wait(timDelay);  
    return Max_Level;
}
//-------------------------------------------------------------
STISTATUS SetPowerMeterOn(IntS gpibAddr)
{
    //GpibGoToLocal(unsigned int gpibAddress);
    STISTATUS status = GpibTalk(gpibAddr, "*RST");
    //GpibTalk(gpibAddr, ":MMEM:LOAD:STAT 1,'D:\\USER\\CONFIG\\PWMETER'"); //Load data set
              TIME.Wait(50msec);  
              status = GpibTalk(gpibAddr, "SYST:DISP:UDP ON; *WAIT");
              TIME.Wait(50msec);  
              status = GpibTalk(gpibAddr, "SENS:POW:AC:STAT ON; *WAI");
              TIME.Wait(50msec);  
              status = GpibTalk(gpibAddr, "SENS:FREQ:CENT 6GHz ;*WAI");  //set carrier freq to 1GHz default
              TIME.Wait(50msec);  
              status = GpibTalk(gpibAddr, "SENS:PMET:FREQ 6GHz ;*WAI");  //set power to 1GHz default
              TIME.Wait(50msec);  
              status = GpibTalk(gpibAddr, ":SENS:PMET:STAT ON; *WAI");
    if (status != STISTATUS_OK) return status;
    StiIDriver::WaitmSec(10);  
    return status;
}
//-----------------------------------------------------------------
STISTATUS SetReceiveModeOn(IntS gpibAddr)
{
    
    //GpibGoToLocal(unsigned int gpibAddress);
    STISTATUS status = GpibTalk(gpibAddr, "*RST");
    TIME.Wait(20msec);
    //GpibTalk(gpibAddr, ":MMEM:LOAD:STAT 1,'D:\\USER\\CONFIG\\PWMETER'"); //Load data set
              status = GpibTalk(gpibAddr, "INST:SEL MREC; *WAIT");  //select Measure Receive
    TIME.Wait(20msec);          
              status = GpibTalk(gpibAddr, "SENS:POW:AC:STAT ON; *WAI"); //turn Measure Receive ON
    TIME.Wait(20msec);
    status = GpibTalk(gpibAddr, "SENS:FREQ:CENT 1GHz ;*WAI");  //set carrier freq to 1GHz default          
    if (status != STISTATUS_OK) return status;
    TIME.Wait(20msec);  
    return status;
}

//-------------------------------------------------------------
FloatS GetLevelFromPowerMeter(IntS gpibAddr, FloatS Freq)
{
    FloatS  Max_Level = -300.0;  
    char buf[256];
    float localFreq = Freq;
    sprintf(buf, "SENS:FREQ:CENT %14.3lfHz ;*WAI",localFreq);//set freq to power meter
    STISTATUS status = GpibTalk(gpibAddr, buf);
    TIME.Wait(200msec);
    //sprintf(buf, "SENS:PMET:FREQ %14.3lfHZ ;*WAI",localFreq);//set freq to power meter
    //status = GpibTalk(gpibAddr, buf);
    //if (status != STISTATUS_OK) return status;
    int count = 1;      
    FloatS moreDelay = 0.55;
    //do
    //{
        //TIME.Wait(moreDelay-0.75);
        status = GpibTalk(gpibAddr, ":INIT:IMM;*WAI");
        //status = GpibTalk(gpibAddr, ":INIT;*OPC?");
        if (status != STISTATUS_OK) return status;
        
    do
    {
        //if(count >2){moreDelay = 3;} 
        TIME.Wait(moreDelay);  
      //sprintf(buf, ":READ:PMET?");           //read from power meter
        status = GpibTalk(gpibAddr, ":READ:PMET?");
        TIME.Wait(moreDelay+0.5);
        if (status != STISTATUS_OK) return status;
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        Max_Level = atof(buf);
        if(Max_Level == 0.0000000)
        {
           moreDelay = moreDelay*count;
        }
        count++;      
    }
    while((Max_Level == 0.000000) && (count <41));

    //Max_Level = atof(buf); 
    return Max_Level;
}
//-------------------------------------------------------------
void SetReceiveToFreq(IntS gpibAddr, FloatS Freq)
{
    char buf[256];
    float localFreq = Freq;
    //GPIB.Talk(gpibAddr, "*RST");
    //TIME.Wait(100msec);
    sprintf(buf, "SENS:FREQ:CENT %14.3lfHz ;*WAI",localFreq);//set freq to power meter
    GpibTalk(gpibAddr, buf);
    TIME.Wait(100msec);
    
}
//-------------------------------------------------------------
FloatS GetLevelFromReceive(IntS gpibAddr, FloatS Freq)
{
    FloatS  Max_Level = -300.0;  
    char buf[256];
    float localFreq = Freq;
    //GPIB.Talk(gpibAddr, "*RST");
    //TIME.Wait(100msec);
    //sprintf(buf, "SENS:FREQ:CENT %14.3lfHz ;*WAI",localFreq);//set freq to power meter
    STISTATUS status;// = GpibTalk(gpibAddr, buf);
    //TIME.Wait(100msec);
    //sprintf(buf, "SENS:PMET:FREQ %14.3lfHZ ;*WAI",localFreq);//set freq to power meter
    //status = GpibTalk(gpibAddr, buf);
    //if (status != STISTATUS_OK) return status;
    int count = 1;      
    FloatS moreDelay = 0.55;
    //TIME.Wait(10msec);
    status = GpibTalk(gpibAddr, ":INIT;*WAI);//*OPC?");
    if (status != STISTATUS_OK) return status;
    do
    {
        TIME.Wait(moreDelay*count); 
        status = GpibTalk(gpibAddr, ":CALC:MARK:FUNC:ADEM:CARR?");
        if (status != STISTATUS_OK) return status;
        TIME.Wait(1sec);
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        Max_Level = atof(buf);
        if(Max_Level == 0.0000000)
        {
           //moreDelay = moreDelay + 1.0;
        }
        count++;      
    }
    while((Max_Level == 0.000000) && (count <41));

    //Max_Level = atof(buf); 
    return Max_Level;
}
//------------------------------------------------------
STISTATUS CalRFLevel(IntS gpibAddr, FloatS Freq)
{
    char buf[256];
    float localFreq = Freq;
    STISTATUS status;
    //sprintf(buf, "SENS:FREQ:CENT %14.3lfHz ;*WAI",localFreq);//set freq to power meter
    //status = GpibTalk(gpibAddr, buf);
    //         if (status != STISTATUS_OK) return status;
    SetReceiveToFreq(gpibAddr, Freq);
              TIME.Wait(3sec);  
    //status = GpibTalk(gpibAddr, ":SENS:CORR:COLL PMET;*WAI");
     //       if (status != STISTATUS_OK) return status;
     //        TIME.Wait(9sec);//(64sec);  
    //status = GpibTalk(gpibAddr, ":SENS:CORR:COLL INP;*WAI");
    //         if (status != STISTATUS_OK) return status;
    //         TIME.Wait(9sec);  
    status = GpibTalk(gpibAddr, ":SENS:CORR:COLL PSPL;*WAI"); 
             if (status != STISTATUS_OK) return status;  
             TIME.Wait(9sec);  
    status = GpibTalk(gpibAddr, ":INP:ATT:REC:AUTO:STAT ON;*WAI");  //turn on autoRecal if AbsCal Level out of Cal range
             if (status != STISTATUS_OK) return status; 
             TIME.Wait(2sec);  
 
    TIME.Wait(10msec);          
    return status;
}
//------------------------------------------------------------
STISTATUS GetCalFileFromTable(IntS gpibAddr, FloatS Freq, StringS calFileName)
{
    char buf[256];
    float localFreq = Freq;
    stringstream FileName; FileName.str("");
    FileName<<calFileName;
    
    sprintf(buf, "SENS:FREQ:CENT %14.3lfHz ;*WAI",localFreq);//set freq to power meter
    STISTATUS status = GpibTalk(gpibAddr, buf);
             if (status != STISTATUS_OK) return status;             
    status = GpibTalk(gpibAddr, ":MEM:CORR:CAT?;*WAI");
             if (status != STISTATUS_OK) return status;
             TIME.Wait(10msec);  
    sprintf(buf, "MEM:CORR:SEL %s",(FileName.str().c_str()));//set freq to power meter
    status = GpibTalk(gpibAddr, buf);
             if (status != STISTATUS_OK) return status;   
    TIME.Wait(10msec);          
    return status;
}

//------------------------------------------------------------
STISTATUS PreSetForCNMeas(IntS gpibAddr, FloatS RefLevel, FloatS Freq)
{
    char buf[256];
    float localRefLevel = RefLevel;
    float localFreq = Freq;
    STISTATUS status;
    status = GpibTalk(gpibAddr, "*RST"); //reset spectrum
    GpibTalk(gpibAddr, ":INIT:CONT ON");        // 'cont sweep
    //sprintf(buf, ":MMEM:LOAD:STAT 1,D:\USER\CONFIG\SPECTRUM");//recall config file
    //status = GpibTalk(gpibAddr, buf);
    //status = GpibTalk(gpibAddr,":MMEM:LOAD:STAT 1,D:\\USER\\CONFIG\\SPECTRUM");
    sprintf(buf, ":DISP:WIND:TRAC:SCAL:Y:RLEV %5.2lf", localRefLevel);//set ref level
    status = GpibTalk(gpibAddr, buf);
    GpibTalk(gpibAddr, "*OPC?");
       
    sprintf(buf, ":SENS:FREQ:CENT %9.3lfKHz",(localFreq/1.0e3));//set cent freq
    status = GpibTalk(gpibAddr, buf); 
    //status = GpibTalk(gpibAddr, ":SENS:POW:ACH:PRES CN0; *WAI"); //PRESET TO C/No Mode
    GpibTalk(gpibAddr, "*OPC?");
    
    GpibTalk(gpibAddr, ":INP:ATT:AUTO ON");// 'Optimize level
    GpibTalk(gpibAddr, "*OPC?");
    
    status = GpibTalk(gpibAddr, ":BAND:RES 1kHz"); //res bw 1khz
    GpibTalk(gpibAddr, "*OPC?");
    
    status = GpibTalk(gpibAddr, ":SWEEP:TIME:AUTO ON");   //sweep auto
    GpibTalk(gpibAddr, "*OPC?");
    
    status = GpibTalk(gpibAddr, ":INP:ATT:AUTO ON"); //auto range on
    return status;
}
//------------------------------------------------------------
FloatS CarriesToNoise1Hz(IntS gpibAddr, FloatS Freq, FloatS BWMeasure, FloatS RefLevel)
{
    STISTATUS status;
    char buf[256];
    float localFreq = Freq;
    float localBW   = BWMeasure;
    float CNratio   = 0.0;
    float localRefLevel = RefLevel;
    GpibTalk(gpibAddr, ":SENS:POW:ACH:PRES:RLEV"); //optimize level
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(10msec); 
    
    //sprintf(buf, ":DISP:WIND:TRAC:SCAL:Y:RLEV %5.2fdBm", localRefLevel);//set ref level
    sprintf(buf, ":SENS:POW:ACH:PRES:RLEV %5.2fdBm", localRefLevel);//set ref level
    GpibTalk(gpibAddr, buf);
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(10msec); 
    
    sprintf(buf, ":SENS:FREQ:CENT %16.4lfHz",localFreq);//set cent freq
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;           
    GpibTalk(gpibAddr, "*OPC?");

    sprintf(buf, ":SENS:FREQ:SPAN %16.4lfHz",(localBW*5.0));//set span
    GpibTalk(gpibAddr, buf); 
    GpibTalk(gpibAddr, "*OPC?");
    
    GpibTalk(gpibAddr, ":BAND:RES 1kHz; *OPC?"); //res bw 1khz
    GpibTalk(gpibAddr, ":SWEEP:TIME:AUTO ON");   //sweep auto
    GpibTalk(gpibAddr, "*OPC?");
    GpibTalk(gpibAddr, ":INIT:CONT ON");        // 'cont sweep
    GpibTalk(gpibAddr, "*OPC?");
    GpibTalk(gpibAddr, ":INIT;*WAI") ;            //'Perform sweep with sync
    GpibTalk(gpibAddr, "*OPC?");
    GpibTalk(gpibAddr, ":CALC:MARK:MAX;*OPC?");   //perform a max peak
    GpibTalk(gpibAddr, "*OPC?");
    
    //GpibTalk(gpibAddr, ":CALC:MARK:FUNC:POW:SEL CN0; *WAIT");  //set signal to noise
    GpibTalk(gpibAddr, "*OPC?");
    sprintf(buf, ":SENS:POW:ACH:BWID %16.4f;*WAI", (localBW*2));//(localBW*4)); //set bandwidth measure
    status = GpibTalk(gpibAddr, buf);
    if (status != STISTATUS_OK) return status;
    TIME.Wait(10msec);  
    
    int count = 0;      
    FloatS moreDelay = 1.0;
    do
    {
        TIME.Wait(10msec);
        status = GpibTalk(gpibAddr, ":INIT:CONT OFF");
        TIME.Wait(10msec);
        status = GpibTalk(gpibAddr, ":INIT;*WAI");
        if (status != STISTATUS_OK) return status;
        
        TIME.Wait(moreDelay*1.5); 
        status = GpibTalk(gpibAddr,":CALC:MARK:FUNC:POW:RES? CN0") ;//request markervalue
        if (status != STISTATUS_OK) return status;
                
        TIME.Wait(moreDelay+0.5);
        status = GpibListen(gpibAddr, buf, 255);
        if (status != STISTATUS_OK) return status;
        GpibTalk(gpibAddr, "*WAI");
        
        CNratio = atof(buf);
        if(CNratio == 0.0000000)
        {
           moreDelay = moreDelay + 1.0;
        }
        count++;      
    }
    while((CNratio == 0.000000) && (count <41));
    GpibTalk(gpibAddr, ":INIT:CONT ON; *WAI");        // 'Single sweep
    return CNratio;
}
//----------------------------------------------------
FloatS1D GetNoise10k100k1M(IntS gpibAddr, FloatS Freq)
{
    FloatS1D data(3,0.0); // 3 element array
    float noise;
    float localFreq = Freq/1.0e3; 
    char buf[255];
   //Call SetupStatusReg 'Configure status register
    GpibTalk(gpibAddr, ":MMEM:LOAD:STAT 1,'D:\\USER\\CONFIG\\NOISE10K_001'"); //Load data set
    TIME.Wait(100msec);
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(100msec);
    Set_spectrum_analyzer_center_freq(gpibAddr, (localFreq*1.0e3));    //set CenterFreq
    TIME.Wait(6sec); 
    //sprintf(buf, ":SENS:FREQ:CENT %8.2fKHz",localFreq);//set cent freq
    //GpibTalk(gpibAddr, buf);
    //GpibTalk(gpibAddr, "*OPC?");
   
   //----------Start measurement using the data set loaded ---------------------------
    //GpibTalk(gpibAddr,":DISP:TRAC1:MODE WRITE") ;//Set trace to Clr/Write
    //GpibTalk(gpibAddr, ":INIT;*WAI") ;           //Start the sweep
    
    sprintf(buf, ":CALC:MARK2:X %8.2fKHz", (localFreq+10.0));  //set marker at 10k offset
    GpibTalk(gpibAddr, buf);
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(1sec); 
    GpibTalk(gpibAddr, ":CALC:MARK2:Y?");  //read marker2
    TIME.Wait(100msec);
    GpibListen(gpibAddr, buf, 255);
    noise = atof(buf);
    data[0] = noise;
    
    sprintf(buf, ":CALC:MARK3:X %8.2fKHz", (localFreq+100.0));  //set marker at 100k offset
    GpibTalk(gpibAddr, buf);
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(1sec);
    GpibTalk(gpibAddr, ":CALC:MARK3:Y?");  //read marker3
    TIME.Wait(100msec);
    GpibListen(gpibAddr, buf, 255);
    noise = atof(buf);
    data[1] = noise;
    
    sprintf(buf, ":CALC:MARK4:X %8.2fKHz", (localFreq+1000.0));  //set marker at 1M offset
    GpibTalk(gpibAddr, buf);
    GpibTalk(gpibAddr, "*OPC?");
    TIME.Wait(1sec); 
    GpibTalk(gpibAddr, ":CALC:MARK4:Y?"); //read marker4
    TIME.Wait(100msec);
    GpibListen(gpibAddr, buf, 255);
    noise = atof(buf);
    data[2] = noise;
    
    return data;
}
//------------------------------------------------------
void Spec_Freq_Span(IntS gpibAddr, FloatS FreqSpan)
{
    Set_spectrum_analyzer_freq_span(gpibAddr, FreqSpan);
}


//-------------------------------------------------------
void FSMRInitial(IntS gpibAddr, StringS SpecAnName)
{
    //SpecAnName.GetText();
    char buf[255];
    stringstream localName;
    localName.str("");
    localName << SpecAnName << "';";
   
    GpibInit();
    //sprintf(buf, "%s",SpecAnName.GetText());
    sprintf(buf, "%s",(localName.str().c_str()));
    Spectrum_analyzer_inventory(gpibAddr, buf);
    
}
//-------------------------------------------------------
/*
RF16/Untitled.cpp:305:        STISTATUS status = GpibDeviceListening(addr, &isThere);
RF16/Untitled.cpp:308:            if (GpibTalk(addr, "*IDN?") == STISTATUS_OK)
RF16/Untitled.cpp:311:                if (GpibListen(addr, buf, 255) == STISTATUS_OK)
RF16/Untitled.cpp.old:6:#include "IDrivers/IDrivers/Gpib/GpibIDriver.h"

*/
//-----------------------------------------------------
