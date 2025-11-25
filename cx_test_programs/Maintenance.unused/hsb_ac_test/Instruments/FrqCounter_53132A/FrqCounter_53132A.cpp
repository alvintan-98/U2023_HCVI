/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"
//#include "TestExecApi.h"

#include "../InstrumentToGpib/InstrumentToGpib.h"
#include "FrqCounter_53132A.h"
#include <math.h>

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif


#define	   COUNTER_GPIB_ADDRESS     3 // GPIB address of the frequency counter


int Init_Counter (int gpibAddrc)
{	
	BOOL status = TRUE;
	int backstatus = 0;
	InstrumentWriteGpib(gpibAddrc,":INIT:CONT OFF",0);
	InstrumentWriteGpib(gpibAddrc,"*RST",0);
	InstrumentWriteGpib(gpibAddrc,"*CLS",0);
	InstrumentWriteGpib(gpibAddrc,"*SRE 0",0);
	InstrumentWriteGpib(gpibAddrc,"*ESE 0",0);
	InstrumentWriteGpib(gpibAddrc,":STAT:PRES",0);
	return backstatus;
}
//=============================================================
float Set_Channel_Measure_Frequency_Counter (int gpibAddrc, int chan)
{
    BOOL status = TRUE;
	int backstatus = 0;
	char volts[23];
	char buff[GPIB_LENGTH];
	float FREQUENCY2 = 0.0;
	memset(volts,0,15);

	sprintf(buff,":FUNC 'FREQ %d'",chan);  
	InstrumentWriteGpib(gpibAddrc, buff, 0);    	// meausre frequency on chanX

	InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STAR:SOUR IMM",0);
	InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STOP:SOUR TIM",0);
	InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STOP:TIM .1",0);
	InstrumentWriteGpib(gpibAddrc,"INIT",0);
	InstrumentWriteGpib(gpibAddrc,"FETCH:FREQUENCY?",0);
	InstrumentReadGpib(gpibAddrc, volts, 23);

	 sscanf( volts, "%f", &FREQUENCY2);

return (FREQUENCY2);
}

//================================================================================
BOOL Set_Channel_Standard_Deviation_FreqCounter(int gpibAddrc, int chan, 
												 float *FreqMax,  float *FreqMin, 
												 float *FreqMean, float *FreqSdevCal)
{
	char buff[GPIB_LENGTH];
	int	 test_status ;//= CCV_PASSED;
    BOOL status = TRUE;
	char volts[23];
	char sdev[23], minimum[23], maximum[23], mean[23];

	float  Freq_sdev_min = 0.0, Freq_sdev_max = 150.e-6;
	float  FreqSdev = 0.0;
	memset(volts,0,15);

	status = InstrumentWriteGpib(gpibAddrc,"*RST",0);
	//gpib->Wait(.1);
	status = status & InstrumentWriteGpib(gpibAddrc,"*CLS",0);
	//gpib->Wait(.1);
	status = status & InstrumentWriteGpib(gpibAddrc,"*SRE 0",0);
	status = status & InstrumentWriteGpib(gpibAddrc,"*ESE 0",0);
	
	sprintf(buff,":FUNC 'FREQ %d'",chan);  
	status = status & InstrumentWriteGpib(gpibAddrc, buff, 0);    	// meausre frequency on chanX
	
	status = status & InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STAR:SOUR IMM",0);
	status = status & InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STOP:SOUR TIM",0); 
	status = status & InstrumentWriteGpib(gpibAddrc,":FREQ:ARM:STOP:TIM 3",0);	 //2 second gate time
	status = status & InstrumentWriteGpib(gpibAddrc,":DISP:TEXT:FEED 'CALC3'",0);  //Display Statistics
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVER:TYPE SDEV",0);
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVER ON", 0);
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVER:COUNT 14", 0);	 //do 12 counts
	status = status & InstrumentWriteGpib(gpibAddrc,":TRIG:COUNT:AUTO ON", 0);	 //stop
	status = status & InstrumentWriteGpib(gpibAddrc,":INIT:CONT ON",0);
	//tester->Wait(45);
	status = status & InstrumentWriteGpib(gpibAddrc,":INIT:CONT OFF",0);
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVERAGE:TYPE MIN; :CALC3:DATA?",0);

	status = status & InstrumentReadGpib(gpibAddrc, minimum, 23);
	sscanf( minimum, "%f", &FreqMin);
	
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVERAGE:TYPE MAX; :CALC3:DATA?",0);
	status = status & InstrumentReadGpib(gpibAddrc, maximum, 23);
	sscanf( maximum, "%f", &FreqMax);
	
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVERAGE:TYPE MEAN; :CALC3:DATA?",0);
	status = status & InstrumentReadGpib(gpibAddrc, mean, 23);
	sscanf( mean, "%f", &FreqMean);
	
	status = status & InstrumentWriteGpib(gpibAddrc,":CALC3:AVERAGE:TYPE SDEV; :CALC3:DATA?",0);
	status = status & InstrumentReadGpib(gpibAddrc, sdev, 23);
	sscanf( sdev, "%f", &FreqSdevCal);
	
	//FreqSdevCal[0] = FreqSdev / 10;
/*
if ((Freq_sdev_min >Freq_sdev_cal) || (Freq_sdev_cal >Freq_sdev_max))
	{
		tester->SetFailed();
		test_status = CCV_FAILED;
	sprintf (buff,"Channel 2 Frequency Min = %.5g	 Max = %.5g	 Mean = %.5g", FreqMin, FreqMax, FreqMean );
	tester->DLog(AUTONUM, buff);
	sprintf (buff," Channel 2 Frequency STANDAR DEVIATION = %.5g ",Freq_sdev_cal );
	tester->DLog(AUTONUM, buff);
	}
else 
	{
	sprintf (buff,"Channel 2 Frequency Min = %.5g	 Max = %.5g	 Mean = %.5g", FreqMin, FreqMax, FreqMean );
	tester->DLog(AUTONUM, buff);
	sprintf (buff," Channel 2 Frequency STANDAR DEVIATION = %.5g ",Freq_sdev_cal );
	tester->DLog(AUTONUM, buff);
	}
*/ 
return status;
}


