
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: nspold.h                               $
//    $Revision:: 15                                     $
//    $Modtime:: 14.06.98 15:13           $ $Nokeywords: $
//
//  Environment:
//    Kernel & user mode
//
//
*/

#ifndef __NSPOLD_H__
#define __NSPOLD_H__


#ifndef _NSP_H
#define nsp_UsesAll
#include "nsp.h"
#endif




//
//   A structure representing the input-output buffer for IOCTLs
//   commands nspold device
//

typedef struct _NSPOLD_DEVICE_IOBUFFER
{
  float          fNorma;
  int            Type;
  int            Length;
  ULONG          Error;
  CHAR           LibName[32];
  CHAR           LibVers[32];
  CHAR           LibBild[32];
  CHAR           LibType[32];
} NSPOLD_DEVICE_IOBUFFER, *PNSPOLD_DEVICE_IOBUFFER;


#ifdef __DRIVER__


//
//   The following is the debug print macro- when we are building checked
//   drivers "DBG" will be defined (by the \ddk\setenv.cmd script), and we
//   will see debug messages appearing on the KD screen on the host debug
//   machine. When we build free drivers "DBG" is not defined, and calls
//   to TRACE are removed.
//

#ifdef DBG
#define TRACE(arg) DbgPrint arg
#else
#define TRACE(arg)
#endif




//
//   A structure representing the instance information associated with
//   a particular device
//

typedef struct _NSPOLD_DEVICE_EXTENSION
{
  NSPLibVersion* LibVersion;
  NSPStatus      status;
} NSPOLD_DEVICE_EXTENSION, *PNSPOLD_DEVICE_EXTENSION;





NTSTATUS
nspDrvDispatch(
  IN PDEVICE_OBJECT DeviceObject,
  IN PIRP           Irp);


VOID
nspDrvProcessIOCTL(
  IN PNSPOLD_DEVICE_EXTENSION deviceExtension,
  IN PIRP                     Irp);


VOID
nspDrvUnload(
  IN PDRIVER_OBJECT DriverObject);


VOID
nspDrvGetVersion(
  IN PNSPOLD_DEVICE_IOBUFFER ioBuffer);


VOID
nspDrvDoFFT(
  IN PNSPOLD_DEVICE_IOBUFFER ioBuffer);


#endif //  __DRIVER__




//
//   Define the various device type values. Note that values used by Microsoft
//   Corporation are in the range 0-32767, and 32768-65535 are reserved for use
//   by customers.
//

#define FILE_DEVICE_NSPOLD  0x00008001




//
//   Macro definition for defining IOCTL and FSCTL function control codes. Note
//   that function codes 0-2047 are reserved for Microsoft Corporation, and
//   2048-4095 are reserved for customers.
//

#define NSPOLD_IOCTL_INDEX  0x801




//
//             The nspold device driver IOCTL Definitions
//
//   User mode applications wishing to send IOCTLs to a kernel mode driver
//   must use this file to set up the correct type of IOCTL code permissions.
//
//   Note: this file depends on the file DEVIOCTL.H which contains the macro
//         definition for "CTL_CODE" below. Include that file before you
//         include this one in your source code.
//

#define IOCTL_NSPOLD_GET_LIB_VERSION \
  CTL_CODE(FILE_DEVICE_NSPOLD,       \
           (NSPOLD_IOCTL_INDEX + 1), \
           METHOD_BUFFERED,          \
           FILE_ANY_ACCESS)

#define IOCTL_NSPOLD_START_FFT       \
  CTL_CODE(FILE_DEVICE_NSPOLD,       \
           (NSPOLD_IOCTL_INDEX + 2), \
           METHOD_BUFFERED,          \
           FILE_ANY_ACCESS)



#endif // __NSPOLD_H__

