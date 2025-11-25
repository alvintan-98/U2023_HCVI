
/*
//
//               INTEL CORPORATION PROPRIETARY INFORMATION
//  This software is supplied under the terms of a license agreement or
//  nondisclosure agreement with Intel Corporation and may not be copied
//  or disclosed except in accordance with the terms of that agreement.
//        Copyright (c) 1998-2000 Intel Corporation. All Rights Reserved.
//
//  VSS
//    $Workfile:: nspexp.h                               $
//    $Revision:: 6                                      $
//    $Modtime:: 14.06.98 15:13           $ $Nokeywords: $
//
//  Environment:
//    Kernel & user mode
//
//
*/

#ifndef __NSPEXP_H__
#define __NSPEXP_H__


#ifndef _NSP_H
#define nsp_UsesAll
#include "nsp.h"
#endif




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


#endif //  __DRIVER__


#endif // __NSPEXP_H__

