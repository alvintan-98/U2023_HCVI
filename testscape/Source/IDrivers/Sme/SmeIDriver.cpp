/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../StepBusIo.h"
#include "SmeIDriver.h"

#include "TraceMessage.h"
#include "GpibIDriver.h"

//#ifdef WIN32
//#include "gpib32.h" // copied from nt 
//#else
//#include "sys/ugpib.h"
//#endif

#define SME_MAX_FREQ 6.4e9
#define SME_MIN_FREQ 300e3
#define SME_MAX_LEVEL 16.0
#define SME_MIN_LEVEL -144.0	

typedef struct genState
{
	BOOL gate;
	double level;
	double frequency;
	BOOL modulation;
} genState;

static genState smeState[OEM_BOXES];
static int smePresent  [OEM_BOXES] = {0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0};
// Map boxes to gpib addresses.  -1 means box address not allowed.
static int smeGpibAddress[OEM_BOXES] = {-1,15,11,-1,-1,12,-1,-1,13,14,-1,-1,-1,-1,-1,-1};
static StiSmeBox *localShadows[OEM_BOXES] = 
{
	NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL,NULL
};
//-----------------------------------------------------------------------------
// Sme primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

StiSmeBox *GetSmeBoxPtr(UINT box)
{
	StiSmeBox *ptr;

	ptr = (StiSmeBox *) GetBox(box,BOX_SME);
	if (ptr == NULL)
	{
		if (localShadows[box] == NULL)
			localShadows[box] = new StiSmeBox;
		ptr = localShadows[box];
	}
	return ptr;
}



static void TraceDriver (const char * messageText)
{
#ifdef WIN32
    StiMessageList* messageList = GetMessageList();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_IDRIVER)
        {
            StiTraceMessage message;
            message.SetMessage(messageText);
            message.SetModule("Sme Instrument Driver");
            message.SetObjectId("Sme Driver");
            message.SetType(MESSAGE_TYPE_IDRIVER);
            messageList->AddMessage(message);
        }
    }
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_OVI, STITRACE_STATUS_ERROR );
#endif
}

static void TraceNoSme (UINT box)
{
    	char  msg[128];
		sprintf(msg, "Attempted command on SME that is not there, box %d, GPib addr %d.",
                box, smeGpibAddress[box]);
		TraceDriver (msg);
}

static BOOL SmeWriteGpib(UINT box, const char* command)
{
//-----------------------------------------------------------------------------
// Gpib writes with address calcuation, tracing and shadowing.
//-----------------------------------------------------------------------------
  	BOOL status = TRUE;
	if (IsHWEmulating())
		return TRUE;
	
	STISTATUS stiStatus = GpibTalk(smeGpibAddress[box],command);

    status = (stiStatus==STISTATUS_OK)?TRUE:FALSE;

    return status;
}


BOOL SmeIsSme (UINT box)
{
    if (box < OEM_BOXES)
	{
		if (IsHWEmulating() && StiGetBoxType(box)==BOX_SME)
			smePresent[box]=TRUE;
		return smePresent[box];
	}
    return FALSE;
}


STISTATUS SmeGateOff (UINT box)
{
  	STISTATUS status = STISTATUS_ERROR;
	StiSmeBox *thisBox;
    if (box >= OEM_BOXES)
        return status;
    if (smePresent[box])
    {
    	if ( smeState[box].gate != FALSE)
	    {
			thisBox = GetSmeBoxPtr(box);
			thisBox->ShadowGateState(FALSE);
            const char* GPIBCmd = "OUTP OFF";
            SmeWriteGpib(box, GPIBCmd);
			smeState[box].gate = FALSE;
    	}
  	    status = STISTATUS_OK;
    }
    else
        TraceNoSme (box);
    return status;
}


STISTATUS SmeBoxInit (UINT box)
{
//---------------------------------------------------------------------------
// Initialize the SME.
//---------------------------------------------------------------------------
	STISTATUS status = STISTATUS_ERROR;
	StiSmeBox *thisBox;

	if (box >= OEM_BOXES)
		return status;

	if (IsHWEmulating())
		return STISTATUS_OK;

	if (smePresent[box])
	{
		//GpibSendDeviceClear(FALSE,smeGpibAddress[box]);
        if (SmeWriteGpib(box, "*CLS"))
        {
			thisBox = GetSmeBoxPtr(box);
          //  smePresent[box] = TRUE;
    	    smeState[box].level = 0.0;
        	smeState[box].frequency = 0.0;
            smeState[box].gate = TRUE;  // Forces command output.
            SmeGateOff(box);
			thisBox->ShadowFreq(0.0);
			thisBox->ShadowLevel(0.0);
			thisBox->ShadowGateState(TRUE);
			thisBox->ShadowModState(FALSE);
			thisBox->ShadowGpibAddress(smeGpibAddress[box]);
	    	status = STISTATUS_OK;
        }
        else
            smePresent[box] = FALSE;
    }
    else
        TraceNoSme (box);
    return status;
}


int SmeGetGpibAddress(UINT box)
{
	if (box<OEM_BOXES)
		return smeGpibAddress[box];
	else
		return -1;
}

