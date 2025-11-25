/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the CPU's RS-232 communications port
//-----------------------------------------------------------------------------
#include "Rs232Io.h"


#ifdef WIN32

//
// data
//
// USER Defined
// Constants
#define FC_DTRDSR		0x01
#define FC_RTSCTS		0x02
#define FC_XONXOFF		0x04
#define ASCII_BEL		0x07
#define ASCII_BS		0x08
#define ASCII_LF		0x0A
#define ASCII_CR		0x0D
#define ASCII_XON		0x11
#define ASCII_XOFF		0x13
#define MAXBLOCK		80
#define SUPPORTED_PORTS 4


const	char		*PORT_NAME[SUPPORTED_PORTS] = {"COM1","COM2","COM3","COM4"};
		BYTE		bByteSize, 
					bFlowCtrl;
		DWORD		dwBaudRate;
		BOOL		aborttest;
static	OVERLAPPED	osWrite[SUPPORTED_PORTS];
static	OVERLAPPED	osRead[SUPPORTED_PORTS];
static	HANDLE		portHandle[SUPPORTED_PORTS] = {(HANDLE) -1,(HANDLE) -1,(HANDLE) -1,(HANDLE) -1};


//
// local support functions
//
BOOL SetupConnection (PORT thisPort)
{
	BOOL	fRetVal = TRUE;
	BYTE	bSet;
	DCB		dcb;

	bFlowCtrl = 0;
	bFlowCtrl |= FC_DTRDSR;
	dcb.DCBlength = sizeof(DCB);
	GetCommState(portHandle[thisPort], &dcb);
	dcb.BaudRate = dwBaudRate;
	dcb.ByteSize = bByteSize;
	dcb.Parity = NOPARITY;
	dcb.StopBits = TWOSTOPBITS;

    // setup hardware flow control

	bSet = (BYTE) ((bFlowCtrl & FC_DTRDSR) != 0) ;
	dcb.fOutxDsrFlow = bSet ;
	if (bSet)
		dcb.fDtrControl = DTR_CONTROL_HANDSHAKE ;
	else
		dcb.fDtrControl = DTR_CONTROL_ENABLE ;

	bSet = (BYTE) ((bFlowCtrl & FC_RTSCTS) != 0) ;
	dcb.fOutxCtsFlow = bSet ;
	if (bSet)
		dcb.fRtsControl = RTS_CONTROL_HANDSHAKE ;
	else
		dcb.fRtsControl = RTS_CONTROL_ENABLE ;

   // setup software flow control

	bSet = (BYTE) ((bFlowCtrl & FC_XONXOFF) != 0) ;

	dcb.fInX = dcb.fOutX = bSet ;
	dcb.XonChar = ASCII_XON ;
	dcb.XoffChar = ASCII_XOFF ;
	dcb.XonLim = 10;
	dcb.XoffLim = 10;
	dcb.EofChar = 0x0A;
	dcb.EvtChar = 0x0A;

	// other various settings

	dcb.fBinary = TRUE ;
	dcb.fParity = TRUE ;

	fRetVal = SetCommState(portHandle[thisPort], &dcb ) ;

	return fRetVal;
}



// 
// Exported Functions
//

//
BOOL Rs232IsOpen	(PORT port)
{
	if (portHandle[port] != (HANDLE) -1)
		return TRUE;
	return FALSE;
}

BOOL Rs232Open		(PORT port)
{
	BOOL			fRetVal;
	COMMTIMEOUTS	CommTimeOuts;

	dwBaudRate = CBR_9600;
	bByteSize = 8;
	portHandle[port] = CreateFile 
				(
					PORT_NAME[port], 
					GENERIC_READ | GENERIC_WRITE,
					0,					// exclusive access
					NULL, 				// no security attrs
					OPEN_EXISTING,
					FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, // overlapped I/O
					NULL 
				);

	if (portHandle[port] == (HANDLE) -1 )
		return FALSE;

	fRetVal = SetCommMask(portHandle[port], (EV_RXCHAR | EV_RXFLAG | EV_TXEMPTY | EV_DSR));	// get any early notifications
	fRetVal = SetupComm(portHandle[port], 256, 256);	// setup device buffers
	fRetVal = PurgeComm(portHandle[port], PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR ) ;
	//SLM CommTimeOuts.ReadIntervalTimeout = 0xFFFFFFFF;
	//SLM CommTimeOuts.ReadTotalTimeoutMultiplier = 0;
	//SLM CommTimeOuts.ReadTotalTimeoutConstant = 1000;
	
	CommTimeOuts.ReadIntervalTimeout = 20;
	CommTimeOuts.ReadTotalTimeoutMultiplier = 5; // 5msec * numbytes
	CommTimeOuts.ReadTotalTimeoutConstant = 100; // plus 100 msec

	// CBR_9600 is approximately 1byte/ms. For our purposes, allow
	// double the expected time per character for a fudge factor.
	//SLM CommTimeOuts.WriteTotalTimeoutMultiplier = 2*CBR_9600/dwBaudRate;
	//SLM CommTimeOuts.WriteTotalTimeoutConstant = 0;
	CommTimeOuts.WriteTotalTimeoutMultiplier = 2*CBR_9600/dwBaudRate;
	CommTimeOuts.WriteTotalTimeoutConstant = 20;
	fRetVal = SetCommTimeouts(portHandle[port], &CommTimeOuts);
	fRetVal = SetupConnection(port) ;
	if (fRetVal == FALSE)
		CloseHandle(portHandle[port]);

	osWrite[port].hEvent = CreateEvent(NULL,TRUE,FALSE,PORT_NAME[port]);
	osRead[port].hEvent = CreateEvent(NULL,TRUE,FALSE,PORT_NAME[port]);
	return fRetVal;
}

// Close RS 232 port
BOOL Rs232Close		(PORT port)
{
   // disable event notification and wait for thread
   // to halt
	BOOL		retVal;
	ULONG	errVal;		

	retVal = SetCommMask(portHandle[port], 0);
	errVal = GetLastError();


	// purge any outstanding reads/writes and close device handle
	retVal = PurgeComm(portHandle[port], PURGE_TXABORT | PURGE_RXABORT | PURGE_TXCLEAR | PURGE_RXCLEAR ) ;
	errVal = GetLastError();

   	retVal = CloseHandle(portHandle[port]);
	portHandle[port] = (HANDLE) -1;
	errVal = GetLastError();

	return (retVal);
}


BOOL Rs232Read		(PORT port, char *inString, ULONG nMaxLength, ULONG *bytesRead)
{
	BOOL	readPassed;
	
	char	buffer[128];
	DWORD 	dwLength;
	DWORD 	dwErrorFlags;
	DWORD 	dwError;
	BOOL	fReadStat,
			fRetVal;
	COMSTAT	ComStat;

	readPassed = TRUE;
	buffer[0] = 0x00;
	*inString = 0x00;
	dwLength = 0;
	
	// start OVERLAPPED READ under this thread
	fReadStat = ReadFile(portHandle[port], buffer, nMaxLength, &dwLength, &osRead[port]);

	// if OVERLAPPED read not complete
	if (!fReadStat) 
	{
		// if IO in progress
		if ((dwError=GetLastError()) == ERROR_IO_PENDING) 
		{
			// perform wait here, clear Event when done
			fReadStat = GetOverlappedResult(portHandle[port],&osRead[port],&dwLength,TRUE);
			fRetVal = ResetEvent(osRead[port].hEvent);
			if (fReadStat == FALSE)
			{
				dwError = GetLastError();
				ClearCommError(portHandle[port], &dwErrorFlags, &ComStat);
				dwLength = 0;
				readPassed = FALSE;
			}
			// read was successful, cap off string
			else
			{
				buffer[dwLength] = 0x00;
				strcat(inString,buffer);
			}
		}
		else 
		{
			dwLength = 0;	// some other error occurred
			ClearCommError(portHandle[port], &dwErrorFlags, &ComStat);
			readPassed = FALSE;
		}
	}
	// else it was complete, without error
	else
	{
		buffer[dwLength] = 0x00;
		strcat(inString,buffer);
	}
	
	*bytesRead = dwLength;
	if (dwLength == 0)
		readPassed = FALSE;
	return readPassed;
}


BOOL Rs232Write		(PORT port, const char *outString, ULONG numBytes)
{
	BOOL	fWriteStat,
			fRetVal,
			retVal;
	ULONG	dwBytesWritten;
	ULONG	dwErrorFlags;
	ULONG	dwError;
	ULONG	dwBytesSent=0;
	ULONG	modemStatus,
			attempts;
	COMSTAT	ComStat;
	//char	szError[128]; // debug only
	
	
	retVal = TRUE;
	// Get the state of the DSR (remote's DTR line)
	fWriteStat = GetCommModemStatus(portHandle[port],&modemStatus);

	attempts = 0;
	// if DSR is not active
	if (!(modemStatus & MS_DSR_ON))
	{
		do
		{
			fWriteStat = GetCommModemStatus(portHandle[port],&modemStatus);
			attempts++;
		} while (!(modemStatus & MS_DSR_ON) && attempts < 100000);
	}
	
	if (modemStatus & MS_DSR_ON)
	{
		// Write to COM port using OVERLAPPED 
		fWriteStat = WriteFile(portHandle[port], outString, numBytes,
								   &dwBytesWritten, &osWrite[port]) ;
		
		// if OVERLAPPED operation not complete
		if (!fWriteStat)
		{
			// test for IO pending
			if(GetLastError() == ERROR_IO_PENDING)
			{
				// This is where the wait begins...
				fRetVal = GetOverlappedResult(portHandle[port],&osWrite[port],&dwBytesWritten,TRUE);
				fWriteStat = ResetEvent(osWrite[port].hEvent);
				// if overlapped wait failed
				if (fRetVal == FALSE)
				{
					// get the error, clear the port and report an error
					dwError = GetLastError();
					ClearCommError(portHandle[port],&dwErrorFlags,&ComStat);
					retVal = fRetVal;
					dwBytesSent = 0;
				}
				else
				{
					// get number of bytes written
					dwBytesSent += dwBytesWritten;
			 
					if(dwBytesSent != numBytes)
					{
						retVal = FALSE;
						// some debug code for future use, if necessary
						//wsprintf(szError,"\nProbable Write Timeout: Total of %ld bytes sent: %s", dwBytesSent, outString);
					}
					//else
						//wsprintf(szError,"\n%ld bytes written: %s", dwBytesSent, outString);
					//OutputDebugString(szError);
					
				}
			}
			else
			{
				// some other error occurred
				ClearCommError(portHandle[port], &dwErrorFlags, &ComStat ) ;
				retVal = FALSE;
			}
		}
	}
	else
		retVal = FALSE;

	return (retVal) ;
}

#else // Fusion CX configuration does not support RS-232 yet

BOOL Rs232IsOpen	(PORT port) {return FALSE;};
BOOL Rs232Open		(PORT port) {return FALSE;};
BOOL Rs232Read		(PORT port, char *inString, ULONG nMaxLength, ULONG *bytesRead) {*inString = 0x00; return FALSE;};
BOOL Rs232Write		(PORT port, const char *outString, ULONG numBytes) {return FALSE;};

#endif //ifdef WIN32
