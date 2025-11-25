/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "../StepBusIo.h"
#include "GpibIDriver.h"
#include <math.h>
#include <string.h>


#include "TraceMessage.h"

#ifdef WIN32
#include "gpib32.h" // copied from nt 
static const char* gpib_error_string(int err);
#define snprintf _snprintf
#else
#include "gpib_wrapper.h"
#include "ltx_gpib.hxx"
#endif
#include <stdlib.h> // getenv

#define MAX_GPIB_DEVICES			31
#define INVALID_GPIB_BOARD_ADDRESS -1

//Initialize GPIB board id to -1 to do ibfind.
static int  GPIB0 = -1;
static int GPIB_NUMBER = 0;

// add capbility to run GPIB hardware in simulation (for testing)
static bool use_gpib_hardware();

bool use_gpib_hardware()
{
#ifdef DEBUG
	// pthread_once is preferable but don't want more build library issues right now
    static bool flag_set = false;
    static bool use_hardware = false;
    if (!flag_set)
    {   use_hardware = (getenv("LTX_GPIB_USE_HW_IN_SIM") != NULL) ? true : !IsHWEmulating();
        flag_set = true;
    }
    return use_hardware;
#endif
    return !IsHWEmulating();
}


// device descriptor type
typedef struct
{
	int		handle;
	BOOL	valid;
	BOOL	timeOutFlag;
} DEV_DESC_T;


// list of NI device descriptors and their run-time state
static DEV_DESC_T g_devDescriptor[MAX_GPIB_DEVICES] =
{
	{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},
	{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},
	{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},
	{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},
	{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},{0,FALSE,FALSE},
	{0,FALSE,FALSE}
};

// GPIB card presence flag
static BOOL g_gpib0Present = FALSE;

//-----------------------------------------------------------------------------
// Gpib primative level function.
// Each function maps to one instrument actions. such as setting a voltage.
//-----------------------------------------------------------------------------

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
            message.SetModule("Gpib Instrument Driver");
            message.SetObjectId("Gpib Driver");
            message.SetType(MESSAGE_TYPE_IDRIVER);
            messageList->AddMessage(message);
        }
    }
#else
	StiTraceForEnvision ( messageText, STITRACE_DRIVER_GENERAL, STITRACE_STATUS_ERROR );
#endif
}

void TraceGpib (unsigned int gpibAddress, const char *talkStr)
{
#ifdef WIN32
    StiMessageList *messageList = NULL;
	messageList = GetMessageList ();
    if (messageList)
    {
        if (messageList->GetTransportFilter() & MESSAGE_FILTER_STEPBUS)
        {
            StiTraceMessage message;
			char* messageText = new char[512];
			sprintf (messageText, "Gpib talk addr %d data %s", gpibAddress, talkStr);
            message.SetMessage(messageText);
            message.SetModule("Gpib Instrument Driver");
            message.SetObjectId("Gpib Driver");
            message.SetType(MESSAGE_TYPE_STEPBUS);
            messageList->AddMessage(message);
            delete[] messageText;
        }
    }
#else
	if (IsMessageTraced(STITRACE_DRIVER_STEPBUS,  STITRACE_STATUS_DEBUG))
	{
		char messageText[512];
		sprintf (messageText, "GPIB Talk: addr %d    data  %s", gpibAddress, talkStr);
		StiTraceForEnvision ( messageText, STITRACE_DRIVER_STEPBUS, STITRACE_STATUS_DEBUG );
	}
#endif
}

// ValidGpibAddress checks for GPIB board address selections
static BOOL InvalidGpibAddress (unsigned int address)
{
	BOOL	retVal = FALSE;
	char	message[256];

    if (address > MAX_GPIB_DEVICES-1)
    {        
        sprintf (message,"Invalid GPIB Address %d"/* LoadIDriverString (IDS_DRIVER_TRACE3)*/, address);
        TraceDriver (message);
		retVal = TRUE;
    }
    return retVal;
}

static BOOL ValidGpibHandle(BOOL validFlag, STISTATUS *status)
{
	char	message[256];
	BOOL	retVal = TRUE;
	if (!validFlag)
	{
		sprintf(message,"GPIB Not Initialized");
		TraceDriver(message);
		*status = STISTATUS_ERROR;
		retVal = FALSE;
	}
	return retVal;
}

static BOOL ErrInIbStatus(int ibStatus, const char *subStr, unsigned int addr, STISTATUS *status)
{
	BOOL	retVal = FALSE;
	char	message[256];
	char    buffer[32];
	short	listening;


	// time out flag is not persistent, cleared for every Error scan
	g_devDescriptor[addr].timeOutFlag = FALSE;	

	// if the error bit is set
	if (ibStatus & GPIB_ERR)
	{
		// device or board
		if (addr > 0)
			sprintf(buffer,"GPIB Device Addr %d:",addr);
		else
			sprintf(buffer,"GPIB Board:  ");

		// assume error return
		*status = STISTATUS_ERROR;
		retVal=TRUE;

		if (addr > 0)
		{
		GpibDeviceListening(addr,&listening);

		if (!listening)
		{
			g_devDescriptor[addr].timeOutFlag = TRUE;
			sprintf(message,"%s %s; No Device Listening",buffer,subStr);
			TraceDriver(message);
		}
		// if timeout flag is set
		else if (ibStatus & TIMO)
		{
			g_devDescriptor[addr].timeOutFlag = TRUE;
			*status = STISTATUS_OK;
		}
		else
		{
			int temp_iberr(ThreadIberr());
			snprintf(message, sizeof(message), "%s %s; GPIB Error: %s", buffer, subStr, gpib_error_string(temp_iberr));
			TraceDriver(message);
		}
		}

	}
	return retVal;
}


// Gpib0Init
// Initialize the GPIB 0 board by making it Controller In Charge
// and acquiring device descriptor handles for all GPIB addresses
//
// Assumes that GPIB addresses 0..30 will be fixed throughout process
// i.e. no call to ibpad()

STISTATUS Gpib0Init (void)
{
  	STISTATUS	status = STISTATUS_OK;
	int			gpibAddress,
				gpibStatus;
	DEV_DESC_T	*pD;


	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	if (GPIB0 < 0) 
	{
	    GPIB0 = ibfind(const_cast<char *> ("gpib0"));
	    if (GPIB0 < 0)
	    {
		status = STISTATUS_ERROR;
		char message[256];
		sprintf(message, "BoardInit ibfind Assert GPIB0=%d\n", GPIB0);
		TraceDriver(message);
		return status;
	    }
	}

	// assume GPIB0 not present
	g_gpib0Present = FALSE;

	// reset the GPIB card and place online
	//Don't do this as it resets the gpib board and another process may be using the board.
#if defined (NEVER)
	EnterTerminateSafe();
	gpibStatus=ibonl(GPIB0,1);
	LeaveTerminateSafe();

	if (ErrInIbStatus(gpibStatus,"BoardInit Online Assert",GPIB_NUMBER , &status))
	{
		return status;	
	}
#endif

        // have GPIB become CIC
        EnterTerminateSafe();
        gpibStatus = ibconfig(GPIB0, IbcSC, 1);
	//        gpibStatus = ibrsc(GPIB0, 1);
        LeaveTerminateSafe();

	if (ErrInIbStatus(gpibStatus,"BoardInit CIC Assert",GPIB_NUMBER , &status))
	{
		return status;	
	}

	// have GPIB become controller in charge, assert IFC
	EnterTerminateSafe();
	gpibStatus = ibsic(GPIB0);
        LeaveTerminateSafe();

	if (ErrInIbStatus(gpibStatus,"BoardInit SIC, IFC Assert",GPIB_NUMBER , &status))
	{
		return status;	
	}

	// tell GPIB0 to disable auto polling
	EnterTerminateSafe();
	gpibStatus = ibconfig(GPIB0, IbcAUTOPOLL, 0);
        LeaveTerminateSafe();

	// tell GPIB0 to assert remote enable line
	EnterTerminateSafe();
	gpibStatus = ibconfig(GPIB0,IbcSRE, 1);
	//	gpibStatus = ibsre(GPIB0,1);
        LeaveTerminateSafe();

	if (ErrInIbStatus(gpibStatus,"BoardInit Remote Enable Assert",GPIB_NUMBER , &status))
	{
		return status;
	}
#if !defined (NEVER)
	// loop through all available addresses, acquire device descriptors where necessary
	for (gpibAddress=1;gpibAddress<MAX_GPIB_DEVICES;gpibAddress++)
	{
		pD = &g_devDescriptor[gpibAddress];
		pD->timeOutFlag = FALSE;
		if (!pD->valid)
		{
			// acquire new device descriptor at this address
			// defaults: timeout == 1sec, no secondary address, end message enabled
			//           EOS character is 0
		        EnterTerminateSafe();
		        pD->handle = ibdev(GPIB_NUMBER,gpibAddress,NO_SAD,T1s,1,0);
			// comment out un-addressing the bus on evtc side for test 
			// time.  
			//ibconfig(pD->handle, IbcUnAddr, 1);  // unaddress the device after each operation.
			LeaveTerminateSafe();

			// test for valid handle
			if (pD->handle < 0)
			{
				int temp_ibsta(ThreadIbsta());
				gpibStatus = temp_ibsta; // take copy of IB status word
				if (ErrInIbStatus(gpibStatus,"BoardInit Descriptor Acqisition", gpibAddress, &status))
				{
					return status;				
				}
			}
			else
			  {
				pD->valid = TRUE;
			  }
		}
	}
#else
	Addr4882_t addr[MAX_GPIB_DEVICES+1];
	short foundAddr[MAX_GPIB_DEVICES+1];
	for (gpibAddress= 0; gpibAddress < MAX_GPIB_DEVICES; gpibAddress++) {
		 g_devDescriptor[gpibAddress].handle = -1;
		 addr[gpibAddress] = MakeAddr(gpibAddress+1, 0);
	     }

	addr[gpibAddress-1] = NOADDR;

	EnterTerminateSafe();
	FindLstn(0, addr, foundAddr, MAX_GPIB_DEVICES+1);
	int nLsts = ThreadIbcnt();

        for (gpibAddress = 0; gpibAddress < nLsts; gpibAddress++) {
	    g_devDescriptor[foundAddr[gpibAddress]].handle = ibdev(GPIB_NUMBER, foundAddr[gpibAddress], NO_SAD, T1s, 1, 0);
	    g_devDescriptor[foundAddr[gpibAddress]].valid = TRUE;
	    //ibconfig(g_devDescriptor[foundAddr[gpibAddress]].handle, IbcUnAddr, 1);  // unaddress the device after each operation.
            
	}
	LeaveTerminateSafe();

#endif
	// made it this far, set GPIB0 present TRUE
	g_gpib0Present = TRUE;

    return status;
}


STISTATUS GpibSetTimeOut(unsigned int gpibAddress, double timeout)
{
	STISTATUS	status = STISTATUS_OK;	
	DEV_DESC_T	*pD;
	char		message[256];
	int			gpibStatus,
				timeIndex;
	double		indexedTimeOut;	

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// test timeout value
	if (timeout < 0.0 || timeout > 1000.0)
	{
		sprintf(message,"Invalid Timeout Value %lf",timeout);
		TraceDriver(message);
		return STISTATUS_ERROR;
	}

	timeIndex = 0;
	if (timeout == 0.0)
		timeIndex = 0;
	else
	{
		for (timeIndex=1;timeIndex<17;timeIndex++)
		{
			indexedTimeOut=pow(10.0,(double)(((timeIndex+1)/2)-6));
			if ((timeIndex%2)==0)
				indexedTimeOut *= 3.0;
			if (indexedTimeOut >= timeout)
				break;
		}		
	}

	// set timeout if not emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
	        EnterTerminateSafe();
		gpibStatus = ibconfig(pD->handle,IbcTMO,timeIndex);
		// gpibStatus = ibtmo(pD->handle, timeIndex);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Device Timeout Set", gpibAddress, &status);
	}
	return status;
}


// Set, clear REN line from GPIB
STISTATUS GpibRemoteEnable(BOOL enable)
{
	STISTATUS	status = STISTATUS_OK;
	int			gpibStatus;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	// GPIB board asserts REN
	EnterTerminateSafe();
	gpibStatus = ibconfig(GPIB0,IbcSRE,enable);
	//	gpibStatus = ibsre(GPIB0,enable);
	LeaveTerminateSafe();
	ErrInIbStatus(gpibStatus,"Remote Enable Set", GPIB_NUMBER, &status);

	return status;
}


STISTATUS GpibSetUntalkUnlisten(void)
{
	STISTATUS	status = STISTATUS_OK;
	int gpibStatus = 0;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	// UNL==0x3F=="?" UNT==0x5F=="_"
	EnterTerminateSafe();
#if defined (NEVER)
	gpibStatus = ibcmd(GPIB0, (void*)"?_",2);
#endif
	LeaveTerminateSafe();
	ErrInIbStatus(gpibStatus,"UNTalk, UNListen",GPIB_NUMBER,&status);
	return status;
}


STISTATUS GpibSendTrigger(unsigned int gpibAddress)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus;

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
	        EnterTerminateSafe();
		gpibStatus = ibtrg(pD->handle);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Send Trigger",gpibAddress,&status);
	}
	return status;
}


STISTATUS GpibSendDeviceClear(BOOL allClear, unsigned int gpibAddress)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus;

	if (allClear)
	{
		// return immediately if emulating
		if (!use_gpib_hardware())
			return status;

		// send an interface clear
		EnterTerminateSafe();
		gpibStatus = ibsic(GPIB0);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Send Universal Device Clear",GPIB_NUMBER,&status);
	}
	else
	{
		// test for valid gpibAddress
		if (InvalidGpibAddress(gpibAddress))
			return STISTATUS_ERROR;

		// return immediately if emulating
		if (!use_gpib_hardware())
			return status;		

		pD = &g_devDescriptor[gpibAddress];
		if (ValidGpibHandle(pD->valid,&status))
		{
		        EnterTerminateSafe();
			gpibStatus = ibclr(pD->handle);
			LeaveTerminateSafe();
			ErrInIbStatus(gpibStatus,"Send Selected Device Clear",gpibAddress,&status);
		}
	}
	return status;
}


STISTATUS GpibPollStatusRegister(unsigned int gpibAddress, char *devStatus)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus;
	char		localByte = 0;   // SPR 120219:  initialize to prevent valgrind error.

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
	{
		*devStatus = 0x00;
		return status;
	}
	else
	{
		pD = &g_devDescriptor[gpibAddress];
		if (ValidGpibHandle(pD->valid,&status))
		{
		        EnterTerminateSafe();
			gpibStatus = ibrsp(pD->handle,&localByte);
			LeaveTerminateSafe();
			*devStatus = localByte;
			ErrInIbStatus(gpibStatus,"Poll Status Register",gpibAddress,&status);
		}		
	}
	return status;
}


STISTATUS GpibTalk(unsigned int gpibAddress, const char *talkStr)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus,
				length;
	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
		length = strlen(talkStr);
		EnterTerminateSafe();
		gpibStatus = ibwrt(pD->handle,const_cast<char*>(talkStr),length);
		int temp_iberr(ThreadIberr());
		if (gpibStatus & GPIB_ERR && (temp_iberr & EADR)) {
		    short lstn = 1;
		    if (!(GPIB_ERR & ibln(GPIB0, gpibAddress, NO_SAD, &lstn))) {
			if (lstn) gpibStatus = ibwrt(pD->handle,const_cast<char*>(talkStr),length);
		    }
		}
		LeaveTerminateSafe();
		TraceGpib (gpibAddress, talkStr);
		ErrInIbStatus(gpibStatus,"Talk",gpibAddress,&status);
	}		
	return status;
}



STISTATUS GpibTalkNoEoi(unsigned int gpibAddress, char *talkStr)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus,
				length;

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
	        EnterTerminateSafe();
		ibconfig(pD->handle,IbcEOT, FALSE);
		//		ibeot(pD->handle,FALSE);
		length = strlen(talkStr);
		gpibStatus = ibwrt(pD->handle,talkStr,length);
		TraceGpib (gpibAddress, talkStr);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Talk No EOI",gpibAddress,&status);
		EnterTerminateSafe();
		ibconfig(pD->handle,IbcEOT, TRUE);
		//		ibeot(pD->handle,TRUE);
		LeaveTerminateSafe();
	}		
	return status;
}



STISTATUS GpibTalkBinary(unsigned int gpibAddress, void *image, UINT numBytes, BOOL noEoi=FALSE)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus;

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
	        EnterTerminateSafe();
		ibconfig(pD->handle,IbcEOT,!noEoi);
		//		ibeot(pD->handle,!noEoi);
		gpibStatus = ibwrt(pD->handle,image,numBytes);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Talk",gpibAddress,&status);
		EnterTerminateSafe();
		ibconfig(pD->handle,IbcEOT,TRUE);
		//		ibeot(pD->handle,TRUE);
		LeaveTerminateSafe();
	}		
	return status;
}


STISTATUS GpibListen(unsigned int gpibAddress, char *listenStr, int numBytes)
{
#define BUFFER_SIZE 150000
#define MAX_READ_LENGTH (BUFFER_SIZE-1)
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus,
				length;
	char		buffer[BUFFER_SIZE],
				message[500];

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	if (numBytes < 0 || numBytes > BUFFER_SIZE-1)
	{
		sprintf(message,"GPIB Device Address %d:  Listen numBytes Value %d",gpibAddress,numBytes);
		TraceDriver(message);
		return STISTATUS_ERROR;
	}
	else if (numBytes == 0)
		length = MAX_READ_LENGTH;
	else
		length = numBytes;

        memset(buffer,0x24,sizeof(buffer));
	*listenStr = 0x00;
	// return immediately if emulating
	if (!use_gpib_hardware()){
            buffer[numBytes] = 0x00;
            strncpy(listenStr,buffer,numBytes);
            listenStr[numBytes] = 0x00;
	    return status;
        }

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{

        EnterTerminateSafe();
	gpibStatus = ibrd(pD->handle,buffer,MAX_READ_LENGTH);
        LeaveTerminateSafe();
	/* dlr using ibcnt instead of ibcntl until to get it working for now  */
		if (!ErrInIbStatus(gpibStatus,"Listen",gpibAddress,&status))
		{
			int temp_ibcnt(ThreadIbcnt());
			if (temp_ibcnt >= 0 && temp_ibcnt <= length)
			{
				buffer[temp_ibcnt] = 0x00;
				memcpy(listenStr,buffer,temp_ibcnt);
				listenStr[temp_ibcnt] = 0x00;
			}
			else if (temp_ibcnt > length)
			{
				sprintf(message,"GPIB Device Address %d:  Listen ibcnt > numBytes %d",gpibAddress,temp_ibcnt);
				TraceDriver(message);
				memcpy(listenStr,buffer,length);
				listenStr[length] = 0x00;
				status = STISTATUS_WARNING;
			}
			else
			{
				sprintf(message,"GPIB Device Address %d:  Listen ibcnt invalid... %d",gpibAddress,temp_ibcnt);
				TraceDriver(message);
				status = STISTATUS_ERROR;
				
			}
		}
	}		
	return status;
}


STISTATUS GpibDeviceListening(unsigned int gpibAddress, short *listening)
{
	STISTATUS	status = STISTATUS_ERROR;
	DEV_DESC_T	*pD;
	int		gpibStatus;
	short		localListening;

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	*listening = FALSE;
	// return immediately if emulating
	if (!use_gpib_hardware())
	{
		*listening=TRUE;
		return STISTATUS_OK;
	}
	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
		localListening=0;

                // Clear the specified device
                // Removed following clear line for SPR 102466, caused infinite loop condition 
                // GpibSendDeviceClear(FALSE, gpibAddress);
		
		EnterTerminateSafe();
		gpibStatus = ibln(GPIB0,gpibAddress,NO_SAD,&localListening);
		LeaveTerminateSafe();

		// National Instruments' driver will return ERR with iberr==ENOL
		// if there are no listeners at the GPIB address.
		// or ERR with iberr==EBUS if there are no devices connected to the GPIB bus. 
		// In our case, status is OK even though there are no listeners
		if ((gpibStatus & GPIB_ERR))
                {
                    int temp_iberr(ThreadIberr());
                    if (temp_iberr == ENOL || temp_iberr == EBUS) // no device detected - OK
			status = STISTATUS_OK;
                    else
                        {
                        status = STISTATUS_ERROR;
                        fprintf(stderr, "Error: GpibDeviceListening(): error in checking GPIB device presence at address %d (code = %d)\n", gpibAddress, temp_iberr);
                        }
                }
                else
                     status = STISTATUS_OK;                     
		*listening = (localListening==0)?FALSE:TRUE;		
	}		
	return status;
}


STISTATUS GpibGoToLocal(unsigned int gpibAddress)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus;

	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
	        EnterTerminateSafe();
		gpibStatus = ibloc(pD->handle);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Go To Local",gpibAddress,&status);
	}		
	return status;
}


BOOL GpibTimeOutFlagState(unsigned int gpibAddress)
{
	BOOL retVal;

	retVal = g_devDescriptor[gpibAddress].timeOutFlag;
	g_devDescriptor[gpibAddress].timeOutFlag = FALSE;
	return retVal;
}

BOOL Gpib0Present(void)
{
	return g_gpib0Present;
}

STISTATUS GpibSetEosCharAndMode(unsigned int gpibAddress,int eosMode,int eosChar)
{
	STISTATUS	status = STISTATUS_OK;
	DEV_DESC_T	*pD;
	int			gpibStatus/*,
		        summaryWord*/;


	// test for valid gpibAddress
	if (InvalidGpibAddress(gpibAddress))
		return STISTATUS_ERROR;

	// return immediately if emulating
	if (!use_gpib_hardware())
		return status;

	pD = &g_devDescriptor[gpibAddress];
	if (ValidGpibHandle(pD->valid,&status))
	{
		//summaryWord = 0xFFFF&((eosMode<<8) | eosChar);
		EnterTerminateSafe();
		ibconfig(pD->handle, IbcEOSrd, (eosMode & REOS) == REOS);
		ibconfig(pD->handle, IbcEOSwrt, (eosMode & XEOS) == XEOS);
		ibconfig(pD->handle, IbcEOScmp, (eosMode & GPIB_BIN) == GPIB_BIN);
		ibconfig(pD->handle, IbcEOSchar,  eosChar);
		//		gpibStatus = ibeos(pD->handle,summaryWord);
		LeaveTerminateSafe();
		ErrInIbStatus(gpibStatus,"Set EOS Character and Mode",gpibAddress,&status);
	}		
	return status;
}



#ifdef WIN32
// for array sizes
#ifndef elem_count
#define elem_count(a) sizeof(a)/sizeof(a[0])
#endif

// In Windows the ltxgpib driver is not used so this is a copy of the gpib_error_string
// function implemented in libltxgpib.so. Implement here only for Windows since the
// library version is much more likely to be maintained.
static const char* gpib_error_string(int err) // GNU extension
{
	// Note: this table must be sorted and complete (no missing codes)
	static const char* table[] =
	{
		"EDVR 0: Operating system error or bad handle",
		"ECIC 1: Board not controller in charge",
		"ENOL 2: No listeners",
		"EADR 3: Improper addressing",
		"EARG 4: Bad argument",
		"ESAC 5: Board not system controller",
		"EABO 6: Operation aborted",
		"ENEB 7: Non-existant board",
		"EDMA 8: DMA hardware error",
		"EBTO 9: DMA hardware uP bus timeout",
		"EOIP 10: IO operation in progress",
		"ECAP 11: Capability does not exist",
		"EFSO 12: File system error",
		"EOWN 13: Shareable board exclusively owned",
		"EBUS 14: Bus (GPIB) error",
		"ESTB 15: Lost status byte - Serial poll queue overflow",
		"ESRQ 16: Stuck service request",
		"ER17 17: Unknown error",
		"ER18 18: Unknown error",
		"ER19 19: Unknown error",
		"ETAB 20: Table problem - The return buffer is full",
		"ELCK 21: Board or address is locked",
		"EARM 22: The ibnotify Callback failed to rearm",
		"EHDL 23: The input handle is invalid",
		"ECFG 24: Configuration warning (WCFG)",
		"ER25 25: Unknown error",
		"EWIP 26: Wait already in progress on input ud",
		"ERST 27: The event notification was cancelled - board reset by ibonl",
		"EPWR 28: The system or board has lost power or gone to standby"
	};
	if (err < 0 || static_cast<size_t>(err) > elem_count(table))
	{	return "ERR?: Unknown error code";
	}
	return table[err];
}
#endif
