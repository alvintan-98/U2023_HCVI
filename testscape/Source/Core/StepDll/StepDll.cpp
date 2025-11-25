/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#ifdef WIN32
#include <windows.h>
#include <winioctl.h>	// for DeviceIOControl values
#include "stddkapi.h"		 // common API file for NT, 95, drivers and apps
#include <mmsystem.h>
#else
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <fcntl.h>
#include "../SolarisStepDriver/stb_ioctl.h"
/* Macro replacement for usleep() is MT-Safe */
#define USLEEP_TO_NANO(usecs) {struct timespec ndelay; ndelay.tv_sec=(usecs)/1000000;ndelay.tv_nsec=((usecs) % 1000000) *1000; nanosleep(&ndelay,NULL); } 
#endif

#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/timeb.h>
#include "StepDll.h"
#include "Source/IDrivers/Inventory/MSVSDefs.h"


// Globals
static BOOL       flag1 = 0;
static BOOL       flag2 = 0;
ULONG		  started=0;
unsigned int ints=0;
PULONG		  daddress0=0;
PUSHORT 	  daddress1=0;
ULONG		  addresss[6] = {0l,0l,0l,0l,0l,0l};
ULONG		  result;
int 		  stb0 = -1;

static ULONG currentBMID = 0xffffffff;	// to keep the shadow of box/mod id

static void SetBMID (ULONG id)
{
	if (id != currentBMID)
	{
		*(daddress0+SET_BMID_REG) = id;
		currentBMID = id;
	}
}

#ifdef WIN32
CRITICAL_SECTION	   GlobalCriticalSection; 
OVERLAPPED			   Rdoverlapped;
OVERLAPPED			  *pRdOverlapped;
OVERLAPPED			  *pMiscOverlapped;
OVERLAPPED			  *pWrOverlapped;
OVERLAPPED			   Wroverlapped;
OVERLAPPED			   Miscoverlapped;

HANDLE		  hDevice[4]={NULL,NULL,NULL,NULL};  // holds the handle to be put into the Board object
HANDLE		  ghEvent=NULL;
HANDLE		  ghEvent1=NULL;

#pragma comment (linker, " /SECTION:.stidll,RWS")
#pragma data_seg(".stidll")
volatile unsigned int			DllFlag=0;
volatile bool					InUseFlag=false;
#pragma data_seg()

STEPDLL_WINAPI ULONG WINAPI STI_DEBUG(unsigned int *status)
{
 ULONG cbReturned,error;
 ULONG readparms[3];
 ULONG count = 1;
	if (!flag1)
	{
		*status = (unsigned int) 0;
		return FALSE;
	}
	else
	{
		readparms[0]=0l;
		readparms[1]=5L;
		readparms[2]=1l;
		error=DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_DEBUG, &readparms, SI_PASSTHROUGH_READ_TOSIZE,status,SI_PASSTHROUGH_READ_FROMSIZE+count*sizeof(ULONG),&cbReturned, pRdOverlapped);
		return error;
	}
}

STEPDLL_WINAPI ULONG WINAPI STEP_INT_ENA(unsigned int mask)
{
    if (!flag1)
        return FALSE;
    EnterCriticalSection(&GlobalCriticalSection); 
    *(daddress0+INT_ENABLE_REG/4)|= mask;
	LeaveCriticalSection(&GlobalCriticalSection);
	return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI STEP_INT_STAT_CLR(unsigned int mask)
{
ULONG tempdata32;

	tempdata32 = mask;
	if (!flag1)
	{
		return FALSE;
	}
	else
	{
		*(daddress0+INT_REG/4) = tempdata32;
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI STEP_INT_STATUS(unsigned int *status)
{
 ULONG cbReturned,error;
 ULONG readparms[3];
 ULONG count = 1;
	if (!flag1)
	{
		*status = (unsigned int) 0;
		return FALSE;
	}
	else
	{
		readparms[0]=ULONG (0); 	// region
		readparms[1]=INT_REG/4; 	// offset
		readparms[2]=count;
		error=DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_INT_READ, &readparms, SI_PASSTHROUGH_READ_TOSIZE,status,SI_PASSTHROUGH_READ_FROMSIZE+count*sizeof(ULONG),&cbReturned, pRdOverlapped);
		return error;
	}
}

STEPDLL_WINAPI ULONG WINAPI STEP_TMR_WRITE(unsigned int value, short timerID)
{
ULONG tempoffset,tempdata32;

	switch(timerID)
	{
	case 1:
		tempoffset=TIMER_1_REG; 	// offset
		break;
	case 2:
		tempoffset=TIMER_2_REG; 	// offset
		break;
	default:
		tempoffset=TIMER_1_REG; 	// offset
		break;
	}
	tempdata32 = value << 8;
	if (!flag1)
	{
		return FALSE;
	}
	else
	{
		*(daddress0+tempoffset) = tempdata32;
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI PH_REG_WRITE(unsigned int *datawrite, short regID, short PHGrpID)
{
// PH_Setup_Timer_Register			- 0
// PH_Width_Timer_Register			- 1
// PH_Hold_Timer_Register			- 2
// PH_Output_Drive_Enable_Register	- 3
// PH_Output_Drive_Register 		- 4
// PH_Output_Polarity_Register		- 5
// PH_Port_Control_Register 		- 6
// PH_Interrupt_Connect_Register	- 7
// PH_Group_Control_Register		- 8
// PH Group ID:
//	 Group A						- 0
//	 Group B						- 1
//	 Group C						- 2
//	 Group D						- 3
ULONG offset,suboffset;

	switch(regID)
	{
	case 0:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000000;
			break;
		case 1:
			suboffset = 0x00000020;
			break;
		case 2:
			suboffset = 0x00000040;
			break;
		case 3:
			suboffset = 0x00000060;
			break;
		default:
			suboffset = 0x00000000;
			break;
		}
		offset = PH_SETUP_TIMER_REG/4 + suboffset/4;
		break;
	case 1:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000004;
			break;
		case 1:
			suboffset = 0x00000024;
			break;
		case 2:
			suboffset = 0x00000044;
			break;
		case 3:
			suboffset = 0x00000064;
			break;
		default:
			suboffset = 0x00000004;
			break;
		}
		offset = PH_WIDTH_TIMER_REG/4 + suboffset/4;
		break;
	case 2:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000008;
			break;
		case 1:
			suboffset = 0x00000028;
			break;
		case 2:
			suboffset = 0x00000048;
			break;
		case 3:
			suboffset = 0x00000068;
			break;
		default:
			suboffset = 0x00000008;
			break;
		}
		offset = PH_HOLD_TIMER_REG/4 + suboffset/4;
		break;
	case 3:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x0000000C;
			break;
		case 1:
			suboffset = 0x0000002C;
			break;
		case 2:
			suboffset = 0x0000004C;
			break;
		case 3:
			suboffset = 0x0000006C;
			break;
		default:
			suboffset = 0x0000000C;
			break;
		}
		offset = PH_OUT_DRIVER_EN_REG/4 + suboffset/4;
		break;
	case 4:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000010;
			break;
		case 1:
			suboffset = 0x00000030;
			break;
		case 2:
			suboffset = 0x00000050;
			break;
		case 3:
			suboffset = 0x00000070;
			break;
		default:
			suboffset = 0x00000010;
			break;
		}
		offset = PH_OUT_DRIVER_REG/4 + suboffset/4;
		break;
	case 5:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000014;
			break;
		case 1:
			suboffset = 0x00000034;
			break;
		case 2:
			suboffset = 0x00000054;
			break;
		case 3:
			suboffset = 0x00000074;
			break;
		default:
			suboffset = 0x00000014;
			break;
		}
		offset = PH_OUTPUT_POL_REG/4 + suboffset/4;
		break;
	case 6:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x00000018;
			break;
		case 1:
			suboffset = 0x00000038;
			break;
		case 2:
			suboffset = 0x00000058;
			break;
		case 3:
			suboffset = 0x00000078;
			break;
		default:
			suboffset = 0x00000018;
			break;
		}
		offset = PH_PORT_CNTRL_REG/4 + suboffset/4;
		break;
	case 7:
		switch (PHGrpID)
		{
		case 0:
			suboffset = 0x0000001C;
			break;
		case 1:
			suboffset = 0x0000003C;
			break;
		case 2:
			suboffset = 0x0000005C;
			break;
		case 3:
			suboffset = 0x0000007C;
			break;
		default:
			suboffset = 0x0000001C;
			break;
		}
		offset = PH_INTR_CONNECT_REG/4 + suboffset/4;
		break;
	case 8:
		offset = PH_GRP_CONTROL_REG/4;
		break;
	default:
		break;
	}
	if (!flag1)
	{
		return FALSE;
	}
	else
	{
		*(daddress0+offset) = *datawrite;
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI PH_INP_READ_REG(unsigned int *dataread, short regID)
{
ULONG offset;

	offset = PH_INPUT_READ_REG/4;
	switch (regID)
	{
	case 0:
		offset += PH_INP_GROUP_A/4;
		break;
	case 1:
		offset += PH_INP_GROUP_B/4;
		break;
	case 2:
		offset += PH_INP_GROUP_C/4;
		break;
	case 3:
		offset += PH_INP_GROUP_D/4;
		break;
	default:
		offset += PH_INP_GROUP_A/4;
		break;
	}
	if (!flag1)
	{
		*dataread = (unsigned int) 0;
		return FALSE;
	}
	else
	{
		*dataread = *(daddress0+offset);
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI PH_INTERRUPT_READ_REG(unsigned int *dataread)
{
	if (!flag1)
	{
		*dataread = (unsigned int) 0;
		return FALSE;
	}
	else
	{
		*dataread = *(daddress0+PH_INTR_READ_REG/4);
		return TRUE;
	}
}
									// CallBackID:                   
#define CALLBACK_ID_SEQ_ACCESS	0	// 0 - Access Violation          
#define CALLBACK_ID_SEQ_END		1	// 1 - End of Sequence           
#define CALLBACK_ID_SEQ_TIMOUT	2	// 2 - Sequencer Timeout         
#define CALLBACK_ID_TIMER_1		3	// 3 - Timer1                    
#define CALLBACK_ID_TIMER_2		4	// 4 - Timer2                    
#define CALLBACK_ID_PIO_INTA	5	// 5 - PIO_INTA (Start)          
#define CALLBACK_ID_PIO_INTB	6	// 6 - PIO_INTB (Restart)        
#define CALLBACK_ID_PIO_INTC	7	// 7 - PIO_INTC (End of Wafer)   
#define CALLBACK_ID_PIO_INTD	8	// 8 - PIO_INTD (End of Cassette)

STEPDLL_WINAPI ULONG WINAPI  SETUP_CALLBACK(unsigned int CallBackID)
{
 ULONG			 error;
 ULONG			 ReturnedBytes; 		 // number of bytes returned by a DeviceIoControl call
 ULONG			 writeparms[4];

	EnterCriticalSection(&GlobalCriticalSection); 
	writeparms[0]=ULONG (ghEvent);
	writeparms[1]=ULONG (0);
	writeparms[2]=ULONG (0);
	writeparms[3]=CallBackID;

	if ((hDevice[BOARD0] == NULL) || (hDevice[BOARD0] == INVALID_HANDLE_VALUE)) {
		error = FALSE;
		return error;
	}
	error = DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_SETUP_CALLBACK, writeparms, SI_PASSTHROUGH_WRITE_TOSIZE+sizeof(ULONG),NULL, SI_PASSTHROUGH_WRITE_FROMSIZE, &ReturnedBytes, NULL);
	LeaveCriticalSection(&GlobalCriticalSection);
	return(error);
}

STEPDLL_WINAPI ULONG WINAPI  SET_TIMEOUT(ULONG board,ULONG milliseconds)
{
ULONG cbReturned,error;

	if ((!flag1) || (!flag2)) {
		error = FALSE;
		return error;
	}
	error=DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_SET_TIMEOUT, &milliseconds, SI_SET_TIMEOUT_TOSIZE,NULL, 0, &cbReturned, pMiscOverlapped);
	return(error);
}
#define USEC_OVERHEAD 10
#define GOTO_SLEEP_TIME 1000000
static LONGLONG g_timeCountFrequency = 0;
STEPDLL_WINAPI void WINAPI WINAPI WaitXTime (UINT uSecs)
{
//---------------------------------------------------------------------------
// Wait for required number of microseconds by querying the performance counter.
//---------------------------------------------------------------------------
	if (g_timeCountFrequency == 0)
	{
		LARGE_INTEGER timeFrequency;
		QueryPerformanceFrequency(&timeFrequency);
		g_timeCountFrequency = timeFrequency.QuadPart;
	}
	if (uSecs >= USEC_OVERHEAD)
	{
		ULONGLONG uSecCount = uSecs - USEC_OVERHEAD;
		uSecCount *= g_timeCountFrequency;
		uSecCount /= 1000000;
		LARGE_INTEGER timeCount;
		QueryPerformanceCounter(&timeCount);
		ULONGLONG terminalTimeCount = timeCount.QuadPart + uSecCount;
		ULONGLONG currentTimeCount;
		do
		{
			QueryPerformanceCounter(&timeCount);
			currentTimeCount = timeCount.QuadPart;
		}
		while (currentTimeCount < terminalTimeCount);
	}
}

STEPDLL_WINAPI ULONG WINAPI StiWaitForSequencer (int timeout)
{
 ULONG    int_status = 0l,board = 0l,tempdata32=0l;
 short    timerID = 1;

    if (!InUseFlag) 
        InUseFlag=true;
    else
        return STI_WAIT_BUSY;
    if ((!flag1) || (!flag2)) {
        InUseFlag=false;
        return STI_NOT_PRESENT;
    }
    else {
        if (!SETUP_CALLBACK(CALLBACK_ID_SEQ_ACCESS)) {
            InUseFlag=false;
            return STI_SET_CALLBACK_ERROR;
        }
        if (!SETUP_CALLBACK(CALLBACK_ID_SEQ_END)) {
            InUseFlag=false;
            return STI_SET_CALLBACK_ERROR;
        }
        if (!SETUP_CALLBACK(CALLBACK_ID_SEQ_TIMOUT)) {
            InUseFlag=false;
            return STI_SET_CALLBACK_ERROR;
        }
        if (!STEP_INT_ENA(SEQ_INTR_ENABLE)) {
            InUseFlag=false;
			return STI_INT_ENA_ERROR;
		}
        int waitState = WAIT_OBJECT_0;
        while (! (int_status & SEQ_INTR_ENABLE)) {
            waitState = WaitForSingleObject(ghEvent, timeout);
            if (STEP_INT_STATUS(&int_status) == 0) {
                InUseFlag=false;
                return STI_INT_NOT_SET_ERROR;
            }
        }
		ULONG returnCode = STI_SUCCESFULL;
        InUseFlag=false;
        if (waitState == WAIT_TIMEOUT)
            returnCode = STI_SEQ_TIMEOUT;
		if (int_status & SEQ_INTR_TIMEOUT)
			returnCode = STI_SEQ_TRIGGER_TIMEOUT;
		if (int_status & SEQ_INTR_ACCESS)
			returnCode = STI_SEQ_ACCESS_VIOLATION;
		return returnCode;
    }
}

STEPDLL_WINAPI ULONG WINAPI WaitHTime(unsigned int wait_time)
{
//---------------------------------------------------------------------------
// Wait for required number of microseconds by using stepbus timer.
//---------------------------------------------------------------------------
 ULONG    datawrite,int_status = 0l,board = 0l,tempdata32=0l;
 short    timerID = 1;

    if (!InUseFlag) 
        InUseFlag=true;
    else
        return STI_WAIT_BUSY;
    if ((!flag1) || (!flag2)) {
        InUseFlag=false;
        return STI_NOT_PRESENT;
    }
    else {
        datawrite = (unsigned int) (wait_time/0.12);
        if (!STEP_TMR_WRITE(datawrite,timerID)) {
            InUseFlag=false;
            return STI_TMR_WRITE_ERROR;    // Load Timer 1
        }
        if (!SETUP_CALLBACK(CALLBACK_ID_TIMER_1)) {
            InUseFlag=false;
            return STI_SET_CALLBACK_ERROR;
        }
        if (!STEP_INT_ENA(INT_ENABLE_T1)) {
            InUseFlag=false;
			return STI_INT_ENA_ERROR;
		}
		while ((int_status & 0x00000100) != 0x00000100) {
			WaitForSingleObject(ghEvent,INFINITE);
			if (STEP_INT_STATUS(&int_status) == 0) {
				InUseFlag=false;
				return STI_INT_NOT_SET_ERROR;
			}
		}
		InUseFlag=false;
		return STI_SUCCESFULL;
	}
}

STEPDLL_WINAPI void WINAPI StiWait(UINT uSeconds)
{
//---------------------------------------------------------------------------
// Wait for required number of microseconds by using:
// 1.	Sleep when the time is really long.
// 2.	Using hardware timer, when available.
// 3.	Using software delay, when hardware not available.
//
//	Maximum wait time is 70 minutes, limited by parameter size.
//---------------------------------------------------------------------------
	if (uSeconds >= GOTO_SLEEP_TIME)
		Sleep (uSeconds / 1000);
	else if (WaitHTime(uSeconds) != STI_SUCCESFULL)
		WaitXTime(uSeconds);
}

STEPDLL_WINAPI ULONG WINAPI  StiPioAWait( unsigned int time_out )
{
 ULONG    tempdata32 = 0l,status,int_status = 0l,board = 0l;

    int_status = 0x00000000;
	status = SETUP_CALLBACK(CALLBACK_ID_PIO_INTA);
    status = STEP_INT_ENA(INT_ENABLE_PIOA);    // Enable PIO_A Interrupt,0x00010000 - PIO_INTA
	tempdata32 = *(daddress0+INT_ENABLE_REG/4);
	if ((tempdata32 & INT_ENABLED_PIOA) != INT_ENABLED_PIOA)
		return FALSE;
	while ((int_status & INT_ENABLED_PIOA) != INT_ENABLED_PIOA) {
		status = WaitForSingleObject(ghEvent,time_out);
		STEP_INT_STATUS(&int_status);
		if (status == WAIT_TIMEOUT)
			break;
	}
	if (status == WAIT_TIMEOUT)
		return FALSE;
	return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI  StiPioBWait( unsigned int time_out )
{
 ULONG    status,int_status = 0l,board = 0l,tempdata32 = 0l;

    if ((!flag1) || (!flag2))
        return FALSE;
    int_status = 0x00000000;
	SETUP_CALLBACK(CALLBACK_ID_PIO_INTB);
    status = STEP_INT_ENA(INT_ENABLE_PIOB);    // Enable PIO_A Interrupt, 0x00020000 - PIO_INTB
	tempdata32 = *(daddress0+INT_ENABLE_REG/4);
	if ((tempdata32 & INT_ENABLED_PIOB) != INT_ENABLED_PIOB)
		return FALSE;
	while ((int_status & 0x00010000) != 0x00010000) {
		status = WaitForSingleObject(ghEvent,time_out);
		if (status == WAIT_TIMEOUT)
			break;
		STEP_INT_STATUS(&int_status);
	}
	if (status == WAIT_TIMEOUT)
		return FALSE;
	return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI  StiPioCWait( unsigned int time_out )
{
 ULONG    status,int_status = 0l,board = 0l,tempdata32=0l;

    if ((!flag1) || (!flag2))
        return FALSE;
    int_status = 0x00000000;
	SETUP_CALLBACK(CALLBACK_ID_PIO_INTC);
    status = STEP_INT_ENA(INT_ENABLE_PIOC);    // Enable PIO_A Interrupt, 0x00040000 - PIO_INTC
 	tempdata32 = *(daddress0+INT_ENABLE_REG/4);
    if ((tempdata32 & INT_ENABLED_PIOC) != INT_ENABLED_PIOC)
        return FALSE;
    while ((int_status & 0x00020000) != 0x00020000) {
        status = WaitForSingleObject(ghEvent,time_out);
        if (status == WAIT_TIMEOUT)
            break;
        STEP_INT_STATUS(&int_status);
    }
    if (status == WAIT_TIMEOUT)
        return FALSE;
    return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI  StiPioDWait( unsigned int time_out )
{
 ULONG    status,int_status = 0l,board = 0l,tempdata32=0l;

    if ((!flag1) || (!flag2))
        return FALSE;
    int_status = 0x00000000;
	SETUP_CALLBACK(CALLBACK_ID_PIO_INTD);
    status = STEP_INT_ENA(INT_ENABLE_PIOD);    // Enable PIO_A Interrupt, 0x00080000 - PIO_INTD
	tempdata32 = *(daddress0+INT_ENABLE_REG/4);
	if ((tempdata32 & INT_ENABLED_PIOD) != INT_ENABLED_PIOD)
		return FALSE;
	while ((int_status & 0x00040000) != 0x00040000) {
		status = WaitForSingleObject(ghEvent,time_out);
		if (status == WAIT_TIMEOUT)
			break;
		STEP_INT_STATUS(&int_status);
	}
	if (status == WAIT_TIMEOUT)
		return FALSE;
	return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI  GET_INTS(unsigned int *status)
{
		return 0;
}

BOOL WINAPI DllMain (HANDLE hModule, DWORD fdwReason, LPVOID lpReserved)
{
 OSVERSIONINFO	 VersionInfo;			 // to determine which OS is running
 HANDLE 		 hTargetProcessHandle=NULL;
 HANDLE 		 hSourceProcessHandle=NULL;
 ULONG			 NumberOfBoardsFound=0;  // number of NT boards located, if zero, trouble
 ULONG			 board=0l;
 ULONG			 next_board=0;			 // keeps track of next available board
 ULONG			 ReturnedBytes; 		 // number of bytes returned by a DeviceIoControl call
 CHAR			 deviceName[255];
 

//	HINSTANCE	Module;
	/* function to translate Ring 3 handle to Ring 0 handle */
	typedef DWORD(CALLBACK* OPENVXDHANDLE)(HANDLE);
	OPENVXDHANDLE  OpenVxDHandle = (OPENVXDHANDLE) GetProcAddress(GetModuleHandle("KERNEL32"),"OpenVxDHandle");

	switch (fdwReason)
	{
	case DLL_PROCESS_ATTACH:
	 /* Code from LibMain inserted here.  Return TRUE to keep the
		DLL loaded or return FALSE to fail loading the DLL.
 
		You may have to modify the code in your original LibMain to
		account for the fact that it may be called more than once.
		You will get one DLL_PROCESS_ATTACH for each process that
		loads the DLL. This is different from LibMain which gets
		called only once when the DLL is loaded. The only time this
		is critical is when you are using shared data sections.
		If you are using shared data sections for statically
		allocated data, you will need to be careful to initialize it
		only once. Check your code carefully.
 
		Certain one-time initializations may now need to be done for
		each process that attaches. You may also not need code from
		your original LibMain because the operating system may now
		be doing it for you.
	 */

		InitializeCriticalSection(&GlobalCriticalSection); 
		if (!started)
		{
			DllFlag++;
			started=TRUE;	// only do this code when the process attaches
			// Identify OS
			VersionInfo.dwOSVersionInfoSize=sizeof(OSVERSIONINFO);	// necessary to set this before call to GetVersionEx			
			GetVersionEx(&VersionInfo);

			// Load correct driver and create correct objects, based on OS
			switch(VersionInfo.dwPlatformId)
			{
					case VER_PLATFORM_WIN32_NT: // Win32 on Windows NT/Windows 2000.
				// Open the Device (the Driver should already be loaded--if not, CreateFile will fail)
				// The Driver gives each device with your VID/DID a number, starting with 1
				// This is appended to the end of the name, which is currently set to AMCC
				// This base name can be changed in the Driver source code to better identify your device
				// The name/number combo is used in the CreateFile call to get a handle to your Device
				// To support multiple devices your code will have to do a CreateFile and get a handle to each
				// All further calls use this handle to identify which device you mean
				// The access privledges used below work well for devices, though your device may vary
				
					for (next_board=0; next_board < MUX_BOARD_NUM; next_board++)//check for up to four boards
					{
					sprintf(deviceName,"\\\\.\\SIDRV%d",board+1);//+1 for WIN32 names
					hDevice[next_board]=CreateFile( 			 // For every process open access to the driver object
						deviceName,
						GENERIC_WRITE|GENERIC_READ, 		// if data goes both ways use READ and WRITE
						FILE_SHARE_WRITE|FILE_SHARE_READ,	// if you want multiple program access to the device
						NULL,								// Security attributes go here, but don't really apply to devices 
						OPEN_EXISTING,						// A must for devices
															// The following line is required if access is to be limited
															// by ADMIN privilege:
															// FILE_FLAG_DELETE_ON_CLOSE | FILE_FLAG_OVERLAPPED, for no limit use FILE_FLAG_OVERLAPPED
						FILE_FLAG_OVERLAPPED,				// this requires that an overlapped structure be passed on EVERY call
						NULL);								// template file, not used by the driver
					}
				break;
				default:									// We support Windows NT and 2000 ONLY
					hDevice[BOARD0]=INVALID_HANDLE_VALUE;
				break;
			}//end os switch
		}//end if-not started
		if (hDevice[BOARD0] == INVALID_HANDLE_VALUE)			// Problem accessing driver
			break;
		// Create event to be used by interrupt handling routines
		if (!(ghEvent=CreateEvent(NULL,FALSE,FALSE,NULL)))
			return FALSE;
		DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_GET_BADDR, NULL, 0,addresss, 24, &ReturnedBytes, NULL);    // Map the Board
		daddress0 = (unsigned int *) addresss[0];
		daddress1 = (unsigned short *) addresss[1];
		if ((daddress0 == 0) && (daddress1 == 0)) {
			flag1 = FALSE;
			flag2 = FALSE;
		}
		else {
			flag1 = TRUE;
			flag2 = TRUE;
		}
		currentBMID = -1;
		break;	// end of DLL_PROCESS_ATTACH
	case DLL_THREAD_ATTACH:
		/* Called each time a thread is created in a process that has
		already loaded (attached to) this DLL. Does not get called
		for each thread that exists in the process before it loaded
		the DLL.
 
		Do thread-specific initialization here.
		*/
		break;
 
	case DLL_THREAD_DETACH:
		/* Same as above, but called when a thread in the process
		 exits.
 
		 Do thread-specific cleanup here.
		*/
		break;
 
	case DLL_PROCESS_DETACH:
		/* Code from _WEP inserted here.  This code may (like the
		   LibMain) not be necessary.  Check to make certain that the
		   operating system is not doing it for you.
		 */
		DllFlag--;
		CloseHandle(ghEvent);
		for (next_board=0; next_board < MUX_BOARD_NUM; next_board++)//check for up to four boards
			CloseHandle(hDevice[next_board]);
		DeleteCriticalSection(&GlobalCriticalSection);
		break;

	default:
		break;
	}	// end switch

   // The return value is only used for DLL_PROCESS_ATTACH; all other
   // conditions are ignored.
   return TRUE;   // successful DLL_PROCESS_ATTACH
}

STEPDLL_WINAPI ULONG WINAPI  GET_BADDR(ULONG board,ULONG *addresses)
{
	if ((daddress0==0L)||(daddress1==0))
		return 0L;
	* (addresses) = (ULONG) daddress0;
	*(addresses + 1) = (ULONG) daddress1;
	*(addresses + 2) = NULL;
	*(addresses + 3) = NULL;
	*(addresses + 4) = NULL;
	*(addresses + 5) = NULL;
	return 1L;
}

STEPDLL_WINAPI ULONG WINAPI  INIT_BADDR(ULONG board)
{
ULONG cbReturned,error;
ULONG	addresss[6] = {0l,0l,0l,0l,0l,0l};

	error=DeviceIoControl(hDevice[BOARD0], IOCTL_STEP_GET_BADDR, NULL, 0,addresss, 24, &cbReturned, NULL);
	daddress0 = (unsigned int *) addresss[0];
	daddress1 = (unsigned short *) addresss[1];
	if ((daddress0 == 0) && (daddress1 == 0)) {
		flag1 = FALSE;
		flag2 = FALSE;
	}
	else {
		flag1 = TRUE;
		flag2 = TRUE;
	}
	return(error);
}
// ***************************************************************************************************
// ***** END OF WINDOWS ONLY SECTION
#endif //WIN32
// ***************************************************************************************************

//
// The following code is made only for unix port (at least for a time being)
//
#ifndef WIN32		

#include "TraceMessage.h"

static void TraceStepBus (STEPBUS_TRACE_TYPE type, UINT pinAddress, short data)
{
	if (IsMessageTraced(STITRACE_DRIVER_STEPBUS,  STITRACE_STATUS_DEBUG))
	{
		char messageText[512];
		unsigned short slot, addr;
		slot = (pinAddress >> 9) & 0x1f;
		addr = pinAddress & 0x1ff;
		sprintf (messageText, "Reg Write: slot %2d    addr 0x%04x    data  0x%04x", slot, addr, (unsigned short)data);
//		const char * typeString = LoadIDriverString (IDS_STEP_TRACES + type);
//		sprintf (messageText, LoadIDriverString(IDS_STEP_MESSAGE_TYPE), typeString, pinAddress, data);
		StiTraceForEnvision ( messageText, STITRACE_DRIVER_STEPBUS, STITRACE_STATUS_DEBUG );
	}
}

#endif




STEPDLL_WINAPI ULONG WINAPI REG_0_READ(ULONG board,ULONG offset,ULONG count,ULONG *dataread)
{
	if (!flag1)
	{
		*dataread = (unsigned int) 0;
		return FALSE;
	}
	else
	{
		*dataread = *(daddress0+(offset/4));
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI REG_0_WRITE(ULONG board,ULONG offset,ULONG count,ULONG *writedata)
{
	if (!flag1)
	{
		return FALSE;
	}
	else
	{
		*(daddress0+(offset/4)) = *writedata;
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI REG_1_READ16(ULONG board,ULONG offset,ULONG count,USHORT *dataread)
{

	if (!flag2)
	{
		*dataread = (unsigned short) 0;
		return FALSE;
	}
	else
	{
		*dataread = *(daddress1+ULONG (offset));
		return TRUE;
	}
}

STEPDLL_WINAPI ULONG WINAPI REG_1_WRITE16(ULONG board,ULONG offset,ULONG count,USHORT *writedata)
{
	if (!flag2)
	{
		return FALSE;
	}
	else
	{
		*(daddress1+ULONG (offset)) = *writedata;
		return TRUE;
	}
}


STEPDLL_WINAPI unsigned int WINAPI boxWrite(short box,short module,unsigned int addr, short data)
{
ULONG tempdata32;

	// Check ID to be within limits
	if ((box > 0x000F) || (module > 0x000F))
		return FALSE;

	// Set the ID first
						//76543210 Bit #
						//--------
						//BBBBMMMM Bit Content
	if((!flag1) || (!flag2))
		return FALSE;
	else
	{
	// Set the ID first
		tempdata32 = (ULONG) ((module & 0x000F) + ((box << 4) & 0x00F0));
		SetBMID (tempdata32);
	// Write to StepBus second
	   *(daddress1+ULONG (addr))=data;
#ifdef TRACE_STEPBUSIO
	   TraceStepBus (ST_TYPE_WRITE, addr, data);
#endif
		return TRUE;
	}
}



STEPDLL_WINAPI ULONG WINAPI boxRead(short box,short module,unsigned int addr, unsigned short *dataread)
{
	// Check ID to be within limits
	if ((box > 0x0F) || (module > 0x0F))
		return FALSE;
	// Set the ID first
						//76543210 Bit #
						//--------
						//BBBBMMMM Bit Content	
	if((!flag1) || (!flag2))
	{
		*dataread = (unsigned int) 0;
		return FALSE;
	}
	else
	{
	// Set the ID first
		ULONG tempdata32 = (ULONG) ((module & 0x000F) + ((box << 4) & 0x00F0));
		SetBMID (tempdata32);

		// Read the data
		*dataread = *(daddress1+ULONG (addr));
		return TRUE;
	}
}


STEPDLL_WINAPI ULONG WINAPI boxRead_block(short box,short module,unsigned int addr, unsigned int count, unsigned short *dataread)
{
ULONG status = 0;
ULONG tempdata32;
unsigned int i;
	
	// Check ID to be within limits
	if ((box > 0x0F) || (module > 0x0F))
	{
		return status;
	}
	// Set the ID first
						//76543210 Bit #
						//--------
						//BBBBMMMM Bit Content
	tempdata32 = (ULONG) ((module & 0x000F) + ((box << 4) & 0x00F0));
	if((!flag1) || (!flag2))
	{
		for (i=0;i<count;i++)
		{
			dataread[i] = (unsigned short) 0;
		}
	}
	else
	{
		// Set the Box ID first
		SetBMID (tempdata32);
		// Read the data
		USHORT *readPtr = daddress1+ULONG (addr);
		unsigned short* dataReadPtr = dataread;
		for (i=0;i<count;i++)
		{
//			  status = REG_1_READ16(0,addr, 1, &dataread[i]);
			*dataReadPtr++ = *readPtr;
		}
		// assume this process was successful
		status=1;
	}
	// return condition
	return status;
}

STEPDLL_WINAPI ULONG WINAPI boxWrite_block(short box,short module,unsigned int addr,
												  unsigned int count, unsigned short *datawrite, unsigned int inc)
{
ULONG status = 0;
ULONG tempdata32;
unsigned int i;
	
	// Check ID to be within limits
	if ((box > 0x0F) || (module > 0x0F))
	{
		return status;
	}
	// Set the ID first
						//76543210 Bit #
						//--------
						//BBBBMMMM Bit Content
	tempdata32 = (ULONG) ((module & 0x000F) + ((box << 4) & 0x00F0));
	// if both flags are valid
	if (flag1 && flag2)
	{
		// Set the ID first
		SetBMID (tempdata32);
		// Write the data
		USHORT *writePtr = daddress1+ULONG (addr);
		unsigned short* dataWritePtr = datawrite;
		for (i=0;i<count;i++)
		{
//			  status = REG_1_WRITE16(0,addr, 1, &datawrite[i]);
			*writePtr = *dataWritePtr;
			dataWritePtr +=inc;
		}
		// assume this process was successful
		status = 1;
	}
	return status;
}


// should be 0xBFBF  0x0707

STEPDLL_WINAPI ULONG WINAPI flashIDRead(short box, unsigned short * dataArray)
{
short			module = 0x000F;
unsigned short	data;
unsigned short	dataread[2] = {0,0};
unsigned int	addr;
ULONG			status = 0;

	if ((!flag1) || (!flag2)) {
		dataArray[0] = 0;
		dataArray[1] = 0;
		return status;
	}
//	Read Flash ID
	module = (short) 0x000F;					// Flash is always at module 15

	addr = (unsigned int) 0x00005555;			// Must be shifted to convert from byte to word boundary
	data = (unsigned short) 0xAAAA;
	status = boxWrite(box,module,addr,data);	// Sets up Box/Module ID, outputs addr/data
	addr = (unsigned int) 0x00002AAA;
	data = 0x5555;
	status = REG_1_WRITE16(0,addr,1,&data); 	// Box/Module ID already set above
	addr = (unsigned int) 0x00005555;
	data = (unsigned short) 0x9090;
	status = REG_1_WRITE16(0,addr,1,&data);

	// set address 0 to retrieve manufacturer's code
	addr = (unsigned int) 0x00000000;

	// perform 5 StepBus reads as a wait for state machine completion
	REG_1_READ16(0,addr, 1, &dataread[0]);
	REG_1_READ16(0,addr, 1, &dataread[0]);
	REG_1_READ16(0,addr, 1, &dataread[0]);
	REG_1_READ16(0,addr, 1, &dataread[0]);
	REG_1_READ16(0,addr, 1, &dataread[0]);
	
	// read the manufacturer's code
	status = REG_1_READ16(0,addr, 1, &dataread[0]);

	// read the device code at address 1
	addr = (unsigned int) 0x00000001;
	status = REG_1_READ16(0,addr, 1, &dataread[1]);

	// product identification mode exit
	addr = (unsigned int) 0x5555;
	data = (unsigned short) 0xAAAA;
	status = REG_1_WRITE16(0,addr,1,&data);
	addr = (unsigned int) 0x2AAA;
	data = (unsigned short) 0x5555;
	status = REG_1_WRITE16(0,addr,1,&data);
	addr = (unsigned int) 0x5555;
	data = (unsigned short) 0xF0F0;
	status = REG_1_WRITE16(0,addr,1,&data);
	dataArray[0] = dataread[0];
	dataArray[1] = dataread[1];
	return(status);
}

//
// Function:  Flash_Page_Read()
//
// Description:
//	 Function reads one page (128 16-bit words) of data from a StepBus 
//	 instrument that contains flash memory. 
//	 All StepBus instruments are assumed to have the following flash 
//	 memory characteristics:
//	 Flash data width is 16-bits.
//	 Flash pages contain 128 data locations (i.e. 128 16-bit cells)
//	 Flash MODULE address is always fixed at 0x0F (Module 15d)
// 
// Inputs:
//	 box		: StepBus box address (0x0..0x0F)
//	 page		: Flash memory page (0..127)
//	 *pageArray : Pointer to page data array.
//	 
// Returns:
//	 0 on success
//	 1 on StepDLL initialization failure, pageArray elements are set to 0
//	 2 on checksum verification failure
//	 page contents copied to pageArray
//
// Revision History
//	 SLM  06/02/2000  Added checksum calculation over page data.
//
STEPDLL_WINAPI ULONG WINAPI Flash_Page_Read(short box, unsigned short page, unsigned short *pageArray)
{
	unsigned int	status=0; 
	unsigned int	boxReadStatus;
	unsigned int	addr,index;
	unsigned short	csum = 0;

	// test initialization flags
	if ((!flag1) || (!flag2)) {

		// memory not mapped, clear pageArray
		for(index = 1 ; index < PAGESIZE;index++)
			*(pageArray+index) = 0;

		// return initialization failure
		status = 1;
	}
	
	else   {
		// define the starting address inside flash memory space
		addr = page*PAGESIZE;

		// perform a boxRead of the flash module to set the box and module
		// Flash module is always at address 15d, 0x0Fh
		boxReadStatus = boxRead(box,(short) FLASH_MODULE,addr,pageArray);

		// if boxRead was successful
		if (boxReadStatus==TRUE)   {
		
			// get first value for checksum
			csum = *pageArray;

			// gather the remaining page array items from flash 
			for(index = 1 ; index < PAGESIZE;index++) {

				// read the Nth page element to pageArray[N]
				unsigned short tmpRead;
				REG_1_READ16(0,addr+index, 1, &tmpRead);
			
				// accumulate checksum, don't include last word
				if (index<(PAGESIZE-1))
					csum += tmpRead;
				
//Endian problem
//#ifndef WIN32
//				tmpRead = (((tmpRead & 0xff) << 8) | (tmpRead & 0xff00) >>8);
//#endif	
				*(pageArray+index) = tmpRead;
			}

			// now bitwise negate csum
			csum = ~csum;
//#ifndef WIN32
//				csum = (((csum & 0xff) << 8) | (csum & 0xff00) >>8);
//#endif		   
			// test page checksum with ours
			if (*(pageArray+(PAGESIZE-1))!=csum)

				// return 2 if not equal
				status = 2;

		}
	}

	// return the status
	return(status);
}



#ifndef WIN32

#define IOCTL_STEP_SETUP_CALLBACK	0x821
#define IOCTL_STEP_DEBUG_READ_1		0x822
#define IOCTL_STEP_DEBUG_READ_2		0x823
#define IOCTL_STEP_DEBUG_WRITE		0x830

/*********************************************************************
*
*  Name 	 :	SbiOpen
*
*  Descript. :	opens the StepBus PCI interface and maps two PCI
*				memory regions into the user address space.
*
*  Globals	 :	
*
*  Parameter :	
*
*  Return	 : file descriptor for step-bus
*
*********************************************************************/
static BOOL flagOpen = FALSE;
int SbiOpen( void )
{
  int len;

	if(stb0 == -1) {
		stb0 = open (STEP_DEVICE, O_RDWR);
		len = 0x2000;
		daddress0 = (unsigned int *) mmap((caddr_t) 0, len, (PROT_READ | PROT_WRITE),MAP_SHARED, stb0, 0);
		len = 0x20000;		/* 128kb stepbus modules space */
		daddress1 = (unsigned short *) mmap((caddr_t) 0, len, (PROT_READ | PROT_WRITE),MAP_SHARED, stb0, 0x20000);
	}
	if ((daddress0 == 0) && (daddress1 == 0) || (stb0== -1)) {
		flag1 = FALSE;
		flag2 = FALSE;
		flagOpen = FALSE;
	}
	else {
		flag1 = TRUE;
		flag2 = TRUE;
		flagOpen = TRUE;
	}
	return (stb0);
}

/*********************************************************************
*
*  Name 	 : SbiClose
*
*  Descript. : closes the step-bus interface
*
*  Globals	 : stb0
*
*  Parameter :	none
*
*  Return	 : value of StepBus file descriptor
*
*********************************************************************/
int SbiClose( void ) 
{	
  int len;

  if (stb0 != -1)
  { 

// remove all mapped pages for both pic memory segments

	if (daddress0)
	{
		len = 0x2000;
		munmap ((char*)daddress0, len);
	}

	if (daddress1)
	{
		len = 0x20000;
		munmap ((char*)daddress1, len);
	}

	close(stb0);
	stb0 = -1;
  }
  return(stb0);
} /* SbiClose */

	
int STEP_INT_ENA(unsigned int mask)
{
  ULONG tempdata32;
  ULONG	*lptr;

	if (!flag1)
		return FALSE;
	lptr = (unsigned int *) (daddress0 + INT_ENABLE_REG/4);
	tempdata32 = *lptr;
	tempdata32 |= mask;
	*lptr = tempdata32;
	return TRUE;

}

int SbiStartEmulation( void )
{
	SbiClose();
	flag1 = FALSE;
	flag2 = FALSE;
	flagOpen = TRUE;
	return(stb0);
}


#define _BSD_TYPES

#include <sys/time.h>

STEPDLL_WINAPI void WINAPI StiWait(UINT uSeconds)
{
	if (uSeconds > 20000) {
		USLEEP_TO_NANO(uSeconds);
	}
	else 
	{
		struct timeval tv;
		double startTime, curTime;
		gettimeofday(&tv,0);
		startTime = (((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
		curTime = startTime;
		while ((curTime - startTime) < uSeconds)
		{
			gettimeofday(&tv,0);
			curTime = (((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
		}
	}
}

STEPDLL_WINAPI ULONG WINAPI  INIT_BADDR(ULONG board)
{
	if (!flagOpen)
		SbiOpen ();

	return TRUE;
}

STEPDLL_WINAPI ULONG WINAPI StiWaitForSequencer (int t_out)
{
  int			tmp_data;
  ULONG			mask;
  double		startTime, curTime, time_out;
  struct		timeval tv;

//old stb driver does not have ioctl implemented, it returns -1
//the new driver that supports interrups returns 2

    tmp_data = 0;

	//	check to see if there is a valid file descriptor before trying to use
	//	it in making an ioctl call - SPR 153623
	//
	if( (stb0 == -1) || (ioctl(stb0, IOCTL_STEP_READ_SEQ_STATUS,&tmp_data) == -1) )
		return STI_NOT_PRESENT;
	mask = SEQ_INTR_ENABLE;					/* Enable seq interrupts */
	STEP_INT_ENA(mask);
	if (t_out == 0)
		time_out = 10e6;
	else
		time_out = (double) t_out*1000;			/* Convert to microseconds */
	gettimeofday(&tv,0);
	startTime = (((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;

	while (TRUE) {
		ioctl (stb0, IOCTL_STEP_READ_SEQ_STATUS, &tmp_data);
		if (tmp_data & SEQ_INTR_ENABLE) {
			if ((tmp_data & SEQ_INTR_ACCESS) == SEQ_INTR_ACCESS)
				return STI_SEQ_ACCESS_VIOLATION;
			if ((tmp_data & SEQ_INTR_TIMEOUT) == SEQ_INTR_TIMEOUT)
				return STI_SEQ_TRIGGER_TIMEOUT;
			if ((tmp_data & SEQ_INTR_END) == SEQ_INTR_END)
				return STI_SUCCESFULL;
		}
		gettimeofday(&tv,0);
		curTime = (((double)tv.tv_sec)*1.0e+6)+tv.tv_usec;
		if ((curTime - startTime) > time_out) {
			return STI_SEQ_TIMEOUT;
		}
	}
	
}
#endif
								

