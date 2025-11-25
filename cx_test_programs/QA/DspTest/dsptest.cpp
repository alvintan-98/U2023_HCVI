/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "dsptest.h"

#include "dsptest.ref"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

DWORD procId;			// needed to connect to the plotter

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
}


extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}


void DigInitTest()
{
	char message[255];
	char comment[255];
	UINT slot;
	UINT matrix2;
	STISTATUS result;
	bool exception;
/*
	const UINT slot_values=4;
	UINT slot_array[slot_values]={5,0,22,22,43};
	UINT slot_invalid[slot_values]={0,1,1,1};
*/
	for (slot=0;slot<slot_values;slot++)
	{



			exception=false;
			try
			{
				result=dig->BoardInit(slot_array[slot]);
			}
			catch (...) 
			{
				exception=true;		
			}
			matrix2=slot_invalid[slot];
			if ((result == STISTATUS_OK) != (matrix2 == 0) || exception)
		{
				sprintf(message,"Init - slot :%d",slot);
				if (exception)
						sprintf(comment,"EXCEPTION!!:%d,slot:%d",result,slot_invalid[slot]);
				else
						sprintf(comment,"STISSTATUS:%d,slot:%d",result,slot_invalid[slot]);


			DLog(AUTONUM,message,comment);
		}
	}

}

void DigConnectTest()
{
	char message[255];
	char comment[255];
	UINT slot;
	UINT channel;
	UINT connect;
	UINT filter;
	UINT range,coupler,imped;
	int matrix1,matrix2;

	STISTATUS result;


/*
	result=dig->Connect(5,1,connect_array[0],filter_array[0],range_array[2]);		
//	sprintf(message,"slot N:%d,channel N:%d,connect:%d,filter:%d,range:%d",slot_array[slot],channel_array[channel],connect,filter,range);
	sprintf(comment,"STISSTATUS:%d,matrix2:%d",result,0);
	DLog(AUTONUM,"test",comment);
*/


	for (slot=0;slot<slot_values;slot++)
		for (channel=0;channel<channel_values;channel++)
			for (connect=0;connect<connect_values;connect++)
				for (filter=0;filter<filter_values;filter++)
					for (range=0;range<range_values;range++)
					{	
						for (coupler=0;coupler<coupler_values;coupler++)
							for (imped=0;imped<imped_values;imped++)
							{
								matrix1=slot_invalid[slot]*channel_invalid[channel]*connect_invalid[connect]*filter_invalid[filter]*range_invalid[range]*coupler_invalid[coupler]*imped_invalid[imped];
								matrix2=slot_invalid[slot]+channel_invalid[channel]+connect_invalid[connect]+filter_invalid[filter]+range_invalid[range]+coupler_invalid[coupler]+imped_invalid[imped];
							if (matrix2>1) 
								continue;

							result=dig->Connect(slot_array[slot],channel_array[channel],connect_array[connect],filter_array[filter],range_array[range],coupler_array[coupler],imped_array[imped]);		
							if ((result == STISTATUS_OK) != (matrix2 == 0))
							{
								sprintf(message,"Connect - slot :%d,channel :%d,connect:%d,filter:%d,range:%d,coupler:%d,imped:%d",slot,channel,connect,filter,range,coupler,imped);
								sprintf(comment,"STISSTATUS:%d,slot:%d,channel:%d,connect:%d,filter:%d,range:%d,coupler:%d,imped:%d",result,slot_invalid[slot],channel_invalid[channel],connect_invalid[connect],filter_invalid[filter],range_invalid[range],coupler_invalid[coupler],imped_invalid[imped]);
								DLog(AUTONUM,message,comment);
							}				
													
							}

						matrix1=slot_invalid[slot]*channel_invalid[channel]*connect_invalid[connect]*filter_invalid[filter]*range_invalid[range];
						matrix2=slot_invalid[slot]+channel_invalid[channel]+connect_invalid[connect]+filter_invalid[filter]+range_invalid[range];
						if (
							(matrix2>1) 
							)
							continue;

						result=dig->Connect(slot_array[slot],channel_array[channel],connect_array[connect],filter_array[filter],range_array[range]);		
						if ((result == STISTATUS_OK) != (matrix2 == 0))
						{
							sprintf(message,"Connect - slot :%d,channel :%d,connect:%d,filter:%d,range:%d",slot,channel,connect,filter,range);
							sprintf(comment,"STISSTATUS:%d,slot:%d,channel:%d,connect:%d,filter:%d,range:%d",result,slot_invalid[slot],channel_invalid[channel],connect_invalid[connect],filter_invalid[filter],range_invalid[range]);
							DLog(AUTONUM,message,comment);
						}

					}
}




void DigDisconnectTest()
{
	char message[255];
	char comment[255];
	UINT slot;
	UINT channel;
	int matrix1,matrix2;
	STISTATUS result;

	for (slot=0;slot<slot_values;slot++)
		for (channel=0;channel<channel_values;channel++)
		{
			
						matrix1=slot_invalid[slot]*channel_invalid[channel];
						matrix2=slot_invalid[slot]+channel_invalid[channel];
						if (matrix2>1) 
							continue;

						result=dig->Disconnect(slot_array[slot],channel_array[channel]);
						if ((result == STISTATUS_OK) != (matrix2 == 0))
						{
							sprintf(message,"Disconnect - slot:%d,channel:%d",slot,channel);
							sprintf(comment,"STISSTATUS:%d,slot:%d,channel:%d",result,slot_invalid[slot],channel_invalid[channel]);
							DLog(AUTONUM,message,comment);
						}

		}
}


void DigSetRangeTest()
{
	char message[255];
	char comment[255];
	UINT slot;
	UINT channel;
	UINT range;
	int matrix1,matrix2;
	STISTATUS result;

	for (slot=0;slot<slot_values;slot++)
		for (channel=0;channel<channel_values;channel++)
			for (range=0;range<range_values;range++)
		{
			
						matrix1=slot_invalid[slot]*channel_invalid[channel]*range_invalid[range];
						matrix2=slot_invalid[slot]+channel_invalid[channel]+range_invalid[range];
						if (matrix2>1) 
							continue;

						result=dig->SetRange(slot_array[slot],channel_array[channel],range_array[range]);
						if ((result == STISTATUS_OK) != (matrix2 == 0))
						{
							sprintf(message,"SetRange - slot:%d,channel:%d,range:%d",slot,channel,range);
							sprintf(comment,"STISSTATUS:%d,slot:%d,channel:%d,range:%d",result,slot_invalid[slot],channel_invalid[channel],range_invalid[range]);
							DLog(AUTONUM,message,comment);
						}

		}
}

void DigSetClockTest()
{
	char message[255];
	char comment[255];
	UINT slot;
	UINT channel;
	UINT clock;
	UINT frequency;
	int matrix1,matrix2;
	STISTATUS result;

	for (slot=0;slot<slot_values;slot++)
		for (channel=0;channel<channel_values;channel++)
			for (clock=0;clock<clock_values;clock++)
				for (frequency=0;frequency<frequency_values;frequency++)
		{
			
						matrix1=slot_invalid[slot]*channel_invalid[channel]*setclock_invalid[clock]*frequency_invalid[frequency];
						matrix2=slot_invalid[slot]+channel_invalid[channel]+setclock_invalid[clock]+frequency_invalid[frequency];
						if (matrix2>1) 
							continue;

						result=dig->SetClock(slot_array[slot],channel_array[channel],clock_array[clock],frequency_array[frequency]);
						if ((result == STISTATUS_OK) != (matrix2 == 0))
						{
							sprintf(message,"SetClock - slot:%d,channel:%d,clock:%d,frequency:%d",slot,channel,clock,frequency);
							sprintf(comment,"STISSTATUS:%d,slot:%d,channel:%d,clock:%d,frequency:%d",result,slot_invalid[slot],channel_invalid[channel],setclock_invalid[clock],frequency_invalid[frequency]);
							DLog(AUTONUM,message,comment);
						}

		}
}


typedef STISTATUS (*CALL_FUNC)(void *, UINT *);

/////////////////////////////
void SampleLoop(int real_params,UINT ** param_invalid, UINT * param_values,void * param_array,CALL_FUNC func,char * func_name, char ** param_name)
{
	char message[255];
	char comment[255];
	char buffer[255];
	int matrix1,matrix2;
	STISTATUS result;

	UINT  param[10];
	bool flag,exception;
	int j;



	for (j=0;j<real_params;j++)
		param[j]=0;
	
	flag=true;
	do
	{
		matrix1=1;
		matrix2=0;
		for (j=0;j<real_params;j++)
		{
			matrix1*=param_invalid[j][param[j]];
			matrix2+=param_invalid[j][param[j]];
		}
		if (matrix2<=1)
		{
			exception=false;
			try
			{
				result=func(param_array,param);
			}
			catch (...) 
			{
				exception=true;		
			}
			if ((result == STISTATUS_OK) != (matrix2 == 0) || exception)
			{
				sprintf(message,"%s - ",func_name);
				if (exception)
					sprintf(comment,"EXCEPTION OCCURED!!!",result);
				else
					sprintf(comment,"STISTATUS:%d ",result);
				for (j=0;j<real_params;j++)
				{
					sprintf(buffer," %d",/*param_name[j],*/param[j]);
					strcat(message,buffer);
					if (param_invalid[j][param[j]]==1)
					{
						sprintf(buffer,"%s ",param_name[j]);
						strcat(comment,buffer);
					}
				}
				DLog(AUTONUM,message,comment);
			}
		}
		
		for (j=real_params-1;j>=0;j--)
		{
			param[j]++;
			if (param[j]<param_values[j]) break;
			param[j]=0;
			if (j==0) flag=false;
		}
	}
	while (flag);


}

///////////////


STISTATUS DigSetClockTestFunc (void * array,UINT * param)
{
	return dig->SetClock(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((DIG_CLOCKSELECT**)array)[2][param[2]],((double**)array)[3][param[3]]);
}


void DigSetClockTest2()
{
//SetClock(slot_array[slot],channel_array[channel],clock_array[clock],frequency_array[frequency]);

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="SetClock";
	char * param_name[10]={"slot","channel","clock","frequency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=clock_values;
	param_array[2]=clock_array;
	param_invalid[2]=setclock_invalid;

	param_values[3]=frequency_values;
	param_array[3]=frequency_array;
	param_invalid[3]=frequency_invalid;


	SampleLoop(4,param_invalid,param_values,param_array, DigSetClockTestFunc,func_name,param_name);


}

STISTATUS DigSelectClockTestFunc (void * array,UINT * param)
{
	return dig->SelectClock(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((DIG_CLOCKSELECT**)array)[2][param[2]]);	
}


void DigSelectClockTest()
{
//SetClock(slot_array[slot],channel_array[channel],clock_array[clock],frequency_array[frequency]);

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="SelectClock";
	char * param_name[10]={"slot","channel","clock","frequency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=clock_values;
	param_array[2]=clock_array;
	param_invalid[2]=selectclock_invalid;

	SampleLoop(3,param_invalid,param_values,param_array, DigSelectClockTestFunc,func_name,param_name);
}




STISTATUS DigBoardInitTestFunc (void * array,UINT * param)
{
/*
	UINT test;
	UINT ** temp;

	temp=	(UINT**)array;
	test=temp[0][param[0]];
*/
	dig->BoardInit(((UINT**)array)[0][param[0]]);

	return STISTATUS_OK;
}


void DigBoardInitTest2()
{
//SetClock(slot_array[slot],channel_array[channel],clock_array[clock],frequency_array[frequency]);

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];
	char * func_name="BoardInit";
	char * param_name[10]={"slot","empty","empty","empty","empty","empty","empty","empty","empty"};

	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	SampleLoop(1,param_invalid,param_values,param_array, DigBoardInitTestFunc,func_name,param_name);


}



STISTATUS DigSetPClockTestFunc (void * array,UINT * param)
{
	return dig->SetPClock(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((double**)array)[2][param[2]],((DIG_PCLOCKMODE**)array)[3][param[3]]);	
}


void DigSetPClockTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="SetPClock";
	char * param_name[10]={"slot","channel","frequency","mode","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=frequency_values;
	param_array[2]=frequency_array;
	param_invalid[2]=frequency_invalid;

	param_values[3]=pclockmode_values;
	param_array[3]=pclockmode_array;
	param_invalid[3]=pclockmode_invalid;


	SampleLoop(4,param_invalid,param_values,param_array, DigSetPClockTestFunc,func_name,param_name);
}



STISTATUS DigStartTestFunc (void * array,UINT * param)
{
	return dig->Start(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]]);	
}


void DigStartTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="Start";
	char * param_name[10]={"slot","channel","startAddress","numPoints","trigger","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=startAddress_values;
	param_array[2]=startAddress_array;
	param_invalid[2]=startAddress_invalid;

	param_values[3]=numPoints_values;
	param_array[3]=numPoints_array;
	param_invalid[3]=numPoints_invalid;

	param_values[4]=trigger_values;
	param_array[4]=trigger_array;
	param_invalid[4]=trigger_invalid;

	SampleLoop(5,param_invalid,param_values,param_array, DigStartTestFunc,func_name,param_name);
}


STISTATUS DigSetTimeoutTestFunc (void * array,UINT * param)
{
	return dig->SetTimeout(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((double**)array)[2][param[2]]);	
}


void DigSetTimeoutTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="SetTimeout";
	char * param_name[10]={"slot","channel","timeout","-","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=timeout_values;
	param_array[2]=timeout_array;
	param_invalid[2]=timeout_invalid;

	SampleLoop(3,param_invalid,param_values,param_array, DigSetTimeoutTestFunc,func_name,param_name);
}

STISTATUS DigWaitTestFunc (void * array,UINT * param)
{
	return dig->Wait(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((double**)array)[2][param[2]]);	
}


void DigWaitTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="Wait";
	char * param_name[10]={"slot","channel","timeout","-","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=timeout_values;
	param_array[2]=timeout_array;
	param_invalid[2]=timeout_invalid;

	SampleLoop(3,param_invalid,param_values,param_array, DigWaitTestFunc,func_name,param_name);
}


STISTATUS DigStopTestFunc (void * array,UINT * param)
{
	return dig->Stop(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]]);
}


void DigStopTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="StopTest";
	char * param_name[10]={"slot","channel","-","-","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;


	SampleLoop(2,param_invalid,param_values,param_array, DigStopTestFunc,func_name,param_name);
}


STISTATUS DigReadDataTestFunc (void * array,UINT * param)
{
	unsigned short * data;
	STISTATUS result;

	if (((UINT**)array)[4][param[4]]==0)
	{
		data=NULL;
		result=dig->ReadData(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],data);	
	}
	else
	{
		if (((UINT**)array)[1][param[1]]==3)
			data=(unsigned short*)malloc(((unsigned long**)array)[3][param[3]]*sizeof(unsigned short)*2);
		else
			data=(unsigned short*)malloc(((unsigned long**)array)[3][param[3]]*sizeof(unsigned short));
		result=dig->ReadData(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],data);	
		free(data);
	}

	return result;
}


void DigReadDataTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="ReadData";
	char * param_name[10]={"slot","channel","startAddress","numPoints","dataArray","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=startAddress_values;
	param_array[2]=startAddress_array;
	param_invalid[2]=startAddress_invalid;

	param_values[3]=numPoints_values;
	param_array[3]=numPoints_array;
	param_invalid[3]=numPoints_invalid;

	param_values[4]=dataArray_values;
	param_array[4]=dataArray_array;
	param_invalid[4]=dataArray_invalid;



	SampleLoop(5,param_invalid,param_values,param_array, DigReadDataTestFunc,func_name,param_name);
}


STISTATUS DigReadWaveformTestFunc (void * array,UINT * param)
{
	float * data;
	STISTATUS result;

	if (((UINT**)array)[4][param[4]]==0)
	{
		data=NULL;
		result=dig->ReadWaveform(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],data);	
	}
	else
	{
		data=(float*)malloc(((unsigned long**)array)[3][param[3]]*sizeof(float));
		result=dig->ReadWaveform(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],data);	
		free(data);
	}

	return result;
}


void DigReadWaveformTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="ReadWaveform";
	char * param_name[10]={"slot","channel","startAddress","numPoints","waveArray","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=startAddress_values;
	param_array[2]=startAddress_array;
	param_invalid[2]=startAddress_invalid;

	param_values[3]=numPoints_values;
	param_array[3]=numPoints_array;
	param_invalid[3]=numPoints_invalid;

	param_values[4]=dataArray_values;
	param_array[4]=dataArray_array;
	param_invalid[4]=dataArray_invalid;



	SampleLoop(5,param_invalid,param_values,param_array, DigReadWaveformTestFunc,func_name,param_name);
}

STISTATUS DigTriggerTestFunc (void * array,UINT * param)
{
	return dig->Trigger(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]]);
}


void DigTriggerTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="Trigger";
	char * param_name[10]={"slot","channel","clock","frequency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;
	
	SampleLoop(2,param_invalid,param_values,param_array, DigTriggerTestFunc,func_name,param_name);
}


STISTATUS DigEnableMarkerTestFunc (void * array,UINT * param)
{
	return dig->EnableMarker(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((DIG_MARKERTYPE**)array)[2][param[2]]);	
}


void DigEnableMarkerTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="EnableMarker";
	char * param_name[10]={"slot","channel","marker","--requency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=marker_values;
	param_array[2]=marker_array;
	param_invalid[2]=marker_invalid;

	SampleLoop(3,param_invalid,param_values,param_array, DigEnableMarkerTestFunc,func_name,param_name);
}

STISTATUS DigDisableMarkerTestFunc (void * array,UINT * param)
{
	return dig->DisableMarker(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((DIG_MARKERTYPE**)array)[2][param[2]]);	
}


void DigDisableMarkerTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="DisableMarker";
	char * param_name[10]={"slot","channel","markertype","-requency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=marker_values;
	param_array[2]=marker_array;
	param_invalid[2]=marker_invalid;

	SampleLoop(3,param_invalid,param_values,param_array, DigDisableMarkerTestFunc,func_name,param_name);
}


STISTATUS DigReadMarkerTestFunc (void * array,UINT * param)
{

	unsigned short * data;
	STISTATUS result;

	if (((UINT**)array)[5][param[5]]==0)
	{
		data=NULL;
		result=dig->ReadMarker(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],((DIG_MARKERTYPE**)array)[4][param[4]],data);	
	}
	else
	{
		data=(unsigned short*)malloc(((unsigned long**)array)[3][param[3]]*sizeof(unsigned short));
		result=dig->ReadMarker(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((unsigned long**)array)[2][param[2]],((unsigned long**)array)[3][param[3]],((DIG_MARKERTYPE**)array)[4][param[4]],data);	
		free(data);
	}

	return result;


//
	return dig->ReadWaveform(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((UINT**)array)[2][param[2]],((UINT**)array)[3][param[3]]);	
}


void DigReadMarkerTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="ReadMarker";
	char * param_name[10]={"slot","startAddress","numPoints","marker","data","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=startAddress_values;
	param_array[2]=startAddress_array;
	param_invalid[2]=startAddress_invalid;

	param_values[3]=numPoints_values;
	param_array[3]=numPoints_array;
	param_invalid[3]=numPoints_invalid;

	param_values[4]=marker_values;
	param_array[4]=marker_array;
	param_invalid[4]=marker_invalid;

	param_values[5]=dataArray_values;
	param_array[5]=dataArray_array;
	param_invalid[5]=dataArray_invalid;



	SampleLoop(6,param_invalid,param_values,param_array, DigReadMarkerTestFunc,func_name,param_name);
}





/////////////

/*
STISTATUS DigSampleTestFunc (void * array,UINT * param)
{
	return dig->Sample(((UINT**)array)[0][param[0]],((UINT**)array)[1][param[1]],((UINT**)array)[2][param[2]],((UINT**)array)[3][param[3]]);	
}


void DigSampleTest()
{

	void * param_array[10];
	UINT * param_invalid[10];
	UINT param_values[10];

	char * func_name="SelectClock";
	char * param_name[10]={"slot","channel","clock","frequency","empty","empty","empty","empty","empty"};


	param_values[0]=slot_values;
	param_array[0]=slot_array;
	param_invalid[0]=slot_invalid;


	param_values[1]=channel_values;
	param_array[1]=channel_array;
	param_invalid[1]=channel_invalid;

	param_values[2]=clock_values;
	param_array[2]=clock_array;
	param_invalid[2]=selectclock_invalid;

	param_values[3]=clock_values;
	param_array[3]=clock_array;
	param_invalid[3]=selectclock_invalid;


	SampleLoop(3,param_invalid,param_values,param_array, DigSampleTestFunc,func_name,param_name);
}
*/
///////////////
















/////////////////////////////////

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    // Start writing your test program here.
	DigInitTest();
	DigConnectTest();
	DigDisconnectTest();
    DigSetRangeTest();

	DigSetClockTest2();
	DigSelectClockTest();


	DigSetPClockTest();
	DigStartTest();
	DigSetTimeoutTest();
	DigWaitTest();
	DigStopTest();
	DigReadDataTest();
	DigReadWaveformTest();
	DigTriggerTest();
	DigEnableMarkerTest();
	DigDisableMarkerTest();
	DigReadMarkerTest();

	TraceMessage("End program");
}
