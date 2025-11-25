/*
 * Copyright (c) 2003 StepTech Inc.
 * All Rights Reserved
 */
//-----------------------------------------------------------------------------
// Low level I/O to the CPU's RS-232 communications port
//-----------------------------------------------------------------------------

#ifndef Rs232Io_H
#define Rs232Io_H


#include "GOemTester.h"
#include "GIDrivers.h"

typedef enum
{
	PORT_COM1,
	PORT_COM2,
	PORT_COM3,
	PORT_COM4
} PORT;

#ifdef __cplusplus

extern void SetEmulating (BOOL);
extern BOOL IsHWEmulating ();

extern void TraceIDriver (const char * messageText, UINT driverId);

C_DRIVER_API IDRIVERS_API BOOL Rs232IsOpen	(PORT port);
C_DRIVER_API IDRIVERS_API BOOL Rs232Open	(PORT port);
C_DRIVER_API IDRIVERS_API BOOL Rs232Read	(PORT port, char *inString, ULONG nMaxLength, ULONG *bytesRead);
C_DRIVER_API IDRIVERS_API BOOL Rs232Write	(PORT port, const char *outString, ULONG numBytes);
#endif //ifdef __cplusplus




#endif
