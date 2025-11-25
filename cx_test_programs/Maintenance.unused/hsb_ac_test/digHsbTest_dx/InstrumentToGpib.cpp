/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"
#include "TestExecApi.h"
#include "InstrumentToGpib.h"
#include <math.h>

//-----------------------------------------------------------------------------
// initialize and reset Spectrum Analyzer
//-----------------------------------------------------------------------------

BOOL InstrumentResetGpib(int gpibAddr, float timeOut)
{
	BOOL status = TRUE;
	short isThere = 0;
	gpib->SetEmulating(FALSE);
	//initialize the GPIB card in PC
	gpib->BoxInit(0);
	gpib->SendDeviceClear(TRUE,0);
	gpib->RemoteEnable(TRUE);

	//find gpib with address on the bus
	for(int i = 0; i<32; i++)
	{
		gpib->DeviceListening(i, &isThere);
		if(isThere)
		{
			if(i ==  gpibAddr)
			{
				break;
			}
		}
	}
	//set timeout to 100s for binary transfer
	STISTATUS stiStatus = gpib->SetTimeOut(gpibAddr,timeOut);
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
	STISTATUS stiStatus  = gpib->Talk(gpibAddr,command, strlen(command));
	gpib->WaitmSec(WRITE_DELAY);
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
    return status;
}

//-----------------------------------------------------------------------------
// Gpib reads with address , 
//-----------------------------------------------------------------------------
BOOL InstrumentReadGpib(int gpibAddr, char* readString, int maxLength)
{

  	BOOL status = TRUE;
	STISTATUS stiStatus  = gpib->Listen(gpibAddr,readString,maxLength);
	//gpib->WaitmSec(50);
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
	BOOL status = TRUE;
	int backstatus;

    status = InstrumentWriteGpib(gpibAddr,"*OPC?",0);
	status = status & InstrumentReadGpib(gpibAddr,rd, strlen(rd));
	sscanf( rd, "%f", &backstatus);
	while(status)
	{
		status = InstrumentReadGpib(gpibAddr,rd, strlen(rd));
		gpib->WaitmSec(delay);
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
	STISTATUS stiStatus  = gpib->PollStatusRegister(gpibAddr, rd);
	gpib->WaitmSec(50);
	status = (stiStatus!=STISTATUS_ERROR)?TRUE:FALSE;
	 //sscanf (meterString, "%lf", &value);
	return(status);
}


