/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"
//#include "TestExecApi.h"

#include "../InstrumentToGpib/InstrumentToGpib.h"
#include "Scope_Hp546.h"
#include <math.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif



#define    SCOPE_GPIB_ADDRESS		25  // GPIB address of the NIST-traceable Spectrum Analyzer (E4401B)
#define    DELAY					 5	// seconds time delay needed for SpecTrum Analyzer to stable 

//-----------------------------------------------------------------------------
// initialize and reset Scope TDS 3054
//-----------------------------------------------------------------------------

//-----------------------------------------------------------------------------
// CHANNEL SCOPE SETUP
//-----------------------------------------------------------------------------
BOOL Scope_Inventory(int gpibAddr)
{
//  Return TRUE is a TDS3054 scope is present on the
//  User GPIB bus, else return FALSE.
    char readString[GPIB_LENGTH];
    char buff[128]				;
	BOOL status           = TRUE;
	BOOL sa_list		  = TRUE;
    int  string_pos       = 0;
	int  bytes			  = 44;
    // The gpib driver must be loaded.
    sprintf(buff, "*IDN?");
    status = InstrumentWriteGpib(gpibAddr, buff, 0);
	status = status & (InstrumentReadGpib(gpibAddr, readString, bytes));
	
    if (strcmp("TDS3054", readString) != 0)
       sa_list = FALSE;
    
	status = status & sa_list ;
    return (status) ;
}
//=====================================================================
BOOL Init_Osciloscope (int gpibAddr)
{
    BOOL status = TRUE;
	int chan1 =1, chan2 =2, chan3 =3, chan4 =4;
	float voltScale		= 2.0e-3;
	float freqScale		= 1.0e-6;
	float vertPosition	= 0.0	;
	float dcOffset		= 0.0	;
	char  DC[3]			= "DC"	;

	status = status & InstrumentWriteGpib( gpibAddr,"FACTORY" ,0) ;
	status = status & InstrumentWriteGpib( gpibAddr,"CLEARMENU" ,0) ;
	InstrumentWaitmSec(100);//tester->Wait(1);
	Set_Channel_Osciloscope (gpibAddr, chan1, voltScale, freqScale, vertPosition, dcOffset, DC);
	InstrumentWaitmSec(100);//tester->Wait(.1);
	Set_Channel_Osciloscope (gpibAddr, chan2, voltScale, freqScale, vertPosition, dcOffset, DC);
	InstrumentWaitmSec(100);//tester->Wait(.1);
	Set_Channel_Osciloscope (gpibAddr, chan3, voltScale, freqScale, vertPosition, dcOffset, DC);
	InstrumentWaitmSec(100);//tester->Wait(.1);
	Set_Channel_Osciloscope (gpibAddr, chan4, voltScale, freqScale, vertPosition, dcOffset, DC);
	InstrumentWaitmSec(100);//tester->Wait(.1);

	return status;
}

//===========================================================================
BOOL Set_Channel_Osciloscope (int gpibAddrc, int chan, float voltScale, 
							  float freqScale, float vertPosition,
							  float dcOffset, char coupling[3] )
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];    
	
	sprintf(buff,"SELECT:CH%1d ON",chan);  
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);	// setup chanX
	
	sprintf(buff,"CH%1d:SCALE %lf",chan, voltScale);			//Volt division 
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    			

	sprintf(buff,"HORIZONTAL:MAIN:SCALE %lf", freqScale);		//time division 
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    			
	
	sprintf(buff,"CH%1d:POSITION %lf",chan, vertPosition);		//hozizontal position
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    			

	sprintf(buff,"CH%1d:OFFSET %lf",chan, dcOffset);			//dc Offset
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    			

	sprintf(buff,"CH%1d:COUPLING %s",chan, coupling);			//coupling
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    	

	status = status & InstrumentWriteGpib(gpibAddrc,"CH1:BANDWIDTH FULL",0); 
	status = status & InstrumentWriteGpib(gpibAddrc,"CH1:IMPEDANCE FIFty",0); 
	status = status & InstrumentWriteGpib(gpibAddrc,"CH1:PROBE 1.0E0",0);
	return status;
}



//-----------------------------------------------------------------------------
// SET_CHANNEL_TRIGGER_OSCILOSCOPE
//-----------------------------------------------------------------------------

BOOL Set_Channel_Trigger_Osciloscope (int gpibAddr, 
									  int chan, 
									  float trigLevel,
									  char slopeTrig[5], 
									  char coupling[3])
{
    BOOL status = TRUE;
	char buff[GPIB_LENGTH];    

	status = status & InstrumentWriteGpib(gpibAddr,"HORIZONTAL:DELAY:STATE ON",0);
	status = status & InstrumentWriteGpib(gpibAddr,"HORIZONTAL:DELAY:STATE 0.0",0);
 	
	sprintf(buff,"TRIGger:A:EDGe:SOUrce CH%d",chan);
	status = status & InstrumentWriteGpib(gpibAddr,buff,0);
	
	sprintf(buff,"TRIGger:A:EDGe:SLOpe %s",slopeTrig);
	status = status & InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"TRIGger:A:EDGe:COUPLing %s",coupling);
	status = status & InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"TRIGger:A:LEVel %lf",trigLevel);
	status = status & InstrumentWriteGpib(gpibAddr,buff,0); //SET TRIGGER AT 950mv
	return status;
}

float Set_Channel_Measure_Rise_or_Fall_Osciloscope (int gpibAddr, 
													int chan, 
													char FallRise[5],
													float percentHI,
													float percentLO)
{
     BOOL status = TRUE;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float SLOPE = 0.0;
	 memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE %s",chan,FallRise); //setup to measure fall or rise 
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI); //setup percent at upper therhold 
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO); //setup percent at lower therhold 
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan); 
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);

	sprintf(buff,"MEASUREMENT:MEAS%1d:DATA?",chan); 
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan); 
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentReadGpib(gpibAddr,volts, 14);

	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);
    sscanf( volts, "%f", &SLOPE);

return (SLOPE);
}
//=================================================================
float  Set_Channel_Measure_Frequency_Osciloscope (int gpibAddr, 
												   int chan, 
												   float percentHI, 
												   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float FREQUENCY1 = 0.0;

	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE FREQUENCY",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);
	sprintf(buff,"MEASUREMENT:MEAS%1d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);

	 sscanf( volts, "%f", &FREQUENCY1);

return (FREQUENCY1);
}


float  Set_Channel_Measure_Period_Osciloscope (int gpibAddr,   
											   int chan,
											   float percentHI,
											   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float PERIOD1 = 0.0;

	memset(volts,0,15);
	
	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE PERIOD",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);
	sprintf(buff,"MEASUREMENT:MEAS%1d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);
	 sscanf( volts, "%f", &PERIOD1);

return (PERIOD1);
}

//========================================================================
float  Set_Channel_Measure_Amplitude_Osciloscope (int gpibAddr, int chan)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float AMPLITUDE1 = 0.0 ;
	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE AMPLITUDE",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"MEASUrement:REFLEVEL:PERCENT:HIGH 95",0);
	InstrumentWriteGpib(gpibAddr,"MEASUrement:REFLEVEL:PERCENT:LOW 5",0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);

	InstrumentWaitmSec(100);//gpib->Wait(.1);
	sprintf(buff,"MEASUREMENT:MEAS%1d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);

	sscanf( volts, "%f", &AMPLITUDE1);

return (AMPLITUDE1);
}
//=======================================================================
float  Set_Channel_Measure_PosEvShoot_Osciloscope (int gpibAddr, 
												   int chan,
												   float percentHI,
												   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float OVERSHOOT1 = 0.0;
	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE POVERSHOOT",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);
	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);

	sprintf(buff,"MEASUREMENT:MEAS%d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);
	 sscanf( volts, "%f", &OVERSHOOT1);

return (OVERSHOOT1);
}
//===================================================================
float  Set_Channel1_Measure_NoEvShoot_Osciloscope (int gpibAddr,
												   int chan,
												   float percentHI,
												   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float OVERSHOOT1 = 0.0;
	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE NOVERSHOOT",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);
	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);

	sprintf(buff,"MEASUREMENT:MEAS%d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);
    sscanf( volts, "%f", &OVERSHOOT1);

return (OVERSHOOT1);
}
//==============================================================================
float  Set_Channel_Measure_PWidth_Osciloscope (int gpibAddr,
											   int chan,
											   float percentHI,
											   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float POSWIDTH1 = 0.0;
	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE PWIDTH",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);
	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);

	sprintf(buff,"MEASUREMENT:MEAS%d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);
    sscanf( volts, "%f", &POSWIDTH1);
return (POSWIDTH1);
}
//=================================================================
float  Set_Channel_Measure_NWidth_Osciloscope (int gpibAddr,
											   int chan,
											   float percentHI,
											   float percentLO)
{
    BOOL status = TRUE;
	 int backstatus = 0;
	 char volts[15];
	 char buff[GPIB_LENGTH];
	 float NEWIDTH1 = 0.0;
	memset(volts,0,15);

	sprintf(buff,"MEASUrement:MEAS%1d:SOURCE%1d CH%1d",chan, chan, chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:TYPE NWIDTH",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:HIGH %lf",percentHI);
	InstrumentWriteGpib(gpibAddr,buff,0);
	sprintf(buff,"MEASUrement:REFLEVEL:PERCENT:LOW %lf",percentLO);
	InstrumentWriteGpib(gpibAddr,buff,0);

	sprintf(buff,"MEASUrement:MEAS%1d:STATE ON",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentWriteGpib(gpibAddr,"HEADER OFF",0);
	InstrumentWaitmSec(100);//gpib->Wait(.1);

	sprintf(buff,"MEASUREMENT:MEAS%d:DATA?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);
	InstrumentReadGpib(gpibAddr,volts, 14);

	sprintf(buff,"MEASUREMENT:MEAS%1d:VALUE?",chan);
	InstrumentWriteGpib(gpibAddr,buff,0);

	InstrumentReadGpib(gpibAddr,volts, 14);
	InstrumentWriteGpib(gpibAddr,"UNLOCK ALL",0);

	 sscanf( volts, "%f", &NEWIDTH1);

return (NEWIDTH1);
}


/*
int Print_Channel1_thr_4_Measure_Frequency_Osciloscope (float Frequency_Meas,float Freq_Min1, float Freq_Max1)
{	
	char			buff[128];
	char			card_name_buff[16];  
	char			test_name_buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;

	 if ((Freq_Min1 >Frequency_Meas) || (Frequency_Meas >Freq_Max1))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"    Frequency Measure %.5g HZ Frequency Min %.5g HZ Frequency Max = %.5g HZ ", Frequency_Meas,Freq_Min1,Freq_Max1  );
		tester->DLog(AUTONUM, buff);
	}

	 else {test_status = CCV_PASSED;
		sprintf (buff,"    Frequency Measure %.5g HZ Frequency Min %.5g HZ Frequency Max = %.5g HZ ", Frequency_Meas,Freq_Min1,Freq_Max1  );
		tester->DLog(AUTONUM, buff);
			}
	
	 return (backstatus);
}

int Print_Channel1_thr_4_Measure_Period_Osciloscope (float Period_Meas,float Freq_Min1, float Freq_Max1)
{	
	char			buff[128];
	char			card_name_buff[16];  
	char			test_name_buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;
	float Freq_cal = 0.0;
//	Freq_cal = 1/Period_Meas;

	 if ((Freq_Min1 >Freq_cal) || (Freq_cal >Freq_Max1))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"    Frequency Measure %.5g HZ Frequency Min %.5g HZ Frequency Max = %.5g HZ ", Freq_cal,Freq_Min1,Freq_Max1  );
		tester->DLog(AUTONUM, buff);
	}

	 else {test_status = CCV_PASSED;
		sprintf (buff,"    Frequency Measure %.5g HZ Frequency Min %.5g HZ Frequency Max = %.5g HZ ", Freq_cal,Freq_Min1,Freq_Max1  );
		tester->DLog(AUTONUM, buff);
			}
	
	 return (backstatus);
}



int Print_Channel1_thr_4_Measure_Rise_Osciloscope (float Rise_Meas, char c[5])
{	
	char			buff[128];
	char			card_name_buff[16];  
	char			test_name_buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;
	float Rise_Max_Limit =  2.5e-9;
	 float Rise_Min_Limit = 0.0;
	 if ((Rise_Min_Limit >Rise_Meas) || (Rise_Meas >Rise_Max_Limit))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"    %s Measure %.5g s   Min %.5g s   Max = %.5g s ", c, Rise_Meas,Rise_Min_Limit,Rise_Max_Limit  );
		tester->DLog(AUTONUM, buff);
	}
	 else {
		 test_status = CCV_PASSED;
	 	sprintf (buff,"    %s Measure %.5g s   Min %.5g s   Max = %.5g s ",c, Rise_Meas,Rise_Min_Limit,Rise_Max_Limit  );
		tester->DLog(AUTONUM, buff);}
	
	 return (backstatus);
}
/*
int Print_Channel1_thr_4_Measure_Amplitude_Osciloscope (float Ampl_Meas)
{	
	char			buff[128];
	char			card_name_buff[16];  
	char			test_name_buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;
	float Ampl_Max_Limit =  500e-3;
	 float Ampl_Min_Limit = 350e-3;
	 if ((Ampl_Min_Limit >Ampl_Meas) || (Ampl_Meas >Ampl_Max_Limit))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"    Amplitude Measure %.5g V		 Min %.5g V		 Max = %.5g V ", Ampl_Meas,Ampl_Min_Limit,Ampl_Max_Limit  );
		tester->DLog(AUTONUM, buff);
	}
	 else {test_status = CCV_PASSED;
	 	sprintf (buff,"    Amplitude Measure %.5g V		 Min %.5g V		 Max = %.5g V ", Ampl_Meas,Ampl_Min_Limit,Ampl_Max_Limit  );
		tester->DLog(AUTONUM, buff);}
	
	 return (backstatus);
}



int Print_Channel1_thr_4_Measure_OverShoot_Osciloscope (float Over_Meas, char d[12])
{	
	char			buff[128];
	char			card_name_buff[16];  
	char			test_name_buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;
	float Over_Max_Limit =  35;
	 float Over_Min_Limit = 0;
	 if ((Over_Min_Limit >Over_Meas) || (Over_Meas >Over_Max_Limit))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"    %s Measure %.5g percent		 Min %.5g Percent		 Max = %.5g Percent ", d, Over_Meas,Over_Min_Limit,Over_Max_Limit  );
		tester->DLog(AUTONUM, buff);
	}
	 else {test_status = CCV_PASSED;
	 	sprintf (buff,"    %s Measure %.5g Percent		 Min %.5g Percent		 Max = %.5g Percent ", d, Over_Meas,Over_Min_Limit,Over_Max_Limit  );
		tester->DLog(AUTONUM, buff);}
	
	 return (backstatus);
}

int Print_Channel1_thr_4_Measure_Width_Osciloscope (float Width_Meas, char g[10],float Width_Min_Limit , float Width_Max_Limit )
{	
	char			buff[128];
	int				test_status = CCV_PASSED;
	BOOL status = TRUE;
	 int backstatus = 0;
//	 float Width_Max_Limit =  11.0e-9;
//	 float Width_Min_Limit = 9.5e-9;
	 if ((Width_Min_Limit >Width_Meas) || (Width_Meas >Width_Max_Limit))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
       	sprintf (buff,"   %s Measure %.5g s		  Min %.5g s		  Max = %.5g s ", g, Width_Meas,Width_Min_Limit,Width_Max_Limit  );
		tester->DLog(AUTONUM, buff);
	}
	 else {test_status = CCV_PASSED;
	 	sprintf (buff,"    %s Measure %.5g s	  Min %.5g s		  Max = %.5g s ", g, Width_Meas,Width_Min_Limit,Width_Max_Limit  );
		tester->DLog(AUTONUM, buff);}
	
	 return (backstatus);
}
*/
