/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"
#include "IDrivers.h"
#include "GpibIDriver.h"
//#include "Gpib.h"
//#include "TestExecApi.h"
#include "InstrumentToGpib.h"
//#include <math.h>

//-----------------------------------------------------------------------------
// initialize and reset Spectrum Analyzer
//-----------------------------------------------------------------------------
BOOL InstrumentResetGpib(int gpibAddr, float timeOut)
{
	BOOL status = TRUE;
	short isThere = 0;
	//gpib->SetEmulating(FALSE);
	//initialize the GPIB card in PC
	Gpib0Init ();
	//StiGpib::BoxInit(gpibAddr);
	GpibSendDeviceClear(TRUE,gpibAddr);
	GpibRemoteEnable(TRUE);

	//find gpib with address on the bus
	for(int i = 0; i<32; i++)
	{
		//gpib->
		GpibDeviceListening(i, &isThere);
		if(isThere)
		{
			if(i ==  gpibAddr)
			{
				break;
			}
		}
	}
	//set timeout to 100s for binary transfer
	STISTATUS stiStatus ; //= gpib->
	stiStatus =	GpibSetTimeOut(gpibAddr,timeOut);
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
	status = status & InstrumentWriteGpib(gpibAddr, "*RST",24);//(gpib->Talk(gpibAddr,"*RST"));
	return status;
}

//-----------------------------------------------------------------------------
// Gpib writes with address ,
//-----------------------------------------------------------------------------
BOOL InstrumentWriteGpib(int gpibAddr, char* command, int bytes = 0)
{
  	BOOL status = TRUE;
	STISTATUS stiStatus ; 
	//gpib->
	stiStatus = GpibTalk(gpibAddr,command);
	//gpib->WaitmSec(WRITE_DELAY);
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
    return status;
}

//-----------------------------------------------------------------------------
// Gpib reads with address , 
//-----------------------------------------------------------------------------
BOOL InstrumentReadGpib(int gpibAddr, char* readString, int maxLength)
{

  	BOOL status = TRUE;
	STISTATUS stiStatus  ;//= gpib->
	stiStatus = GpibListen(gpibAddr,readString,maxLength);
	//gpib->WaitmSec(5);
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
    return status;
}

//-----------------------------------------------------------------------------
// Gpib wait with address , 
//-----------------------------------------------------------------------------
BOOL InstrumentWaitGpib(int gpibAddr, float delay)
{
//  Return TRUE if equipment communicate with GPIB card
//  User GPIB bus, else return FALSE.
    char rd[24];
	char command[32];
	BOOL status = TRUE;
	int backstatus;

    status = InstrumentWriteGpib(gpibAddr,"*OPC?",0);
	status = status & InstrumentReadGpib(gpibAddr,rd, strlen(rd));
	sscanf( rd, "%f", &backstatus);
	while(status == 0)
	{
		status = InstrumentReadGpib(gpibAddr,rd, strlen(rd));
		StiIDriver::WaitmSec(delay); 
	}
	return(status);
}
//-----------------------------------------------------------------------------
// Gpib poll address , 
//-----------------------------------------------------------------------------
BOOL InstrumentResp(int gpibAddr, char *rd)
{

    //char rd[6];
	BOOL status = TRUE;
	int backstatus;
	STISTATUS stiStatus  ;//= gpib->
	stiStatus = GpibPollStatusRegister(gpibAddr, rd);
	StiIDriver::WaitmSec(10); 
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
	 //sscanf (meterString, "%lf", &value);
	return(status);
}
//------------------------------------------------
//------------------------------------------------
void InstrumentWaitmSec(float delay)
{
	StiIDriver::WaitmSec(delay); // WaitmSec(delay);
}
