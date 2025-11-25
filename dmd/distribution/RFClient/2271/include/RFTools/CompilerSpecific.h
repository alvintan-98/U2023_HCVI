
#ifndef CompilerSpecific_H
#define CompilerSpecific_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments.  |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments.    |
 |                                                       |
 *=======================================================*/

/*=======================================================*
 |
 | Purpose: This points to data on the instrument to manage
 |          the exports of data from the receiver.
 |          This will be allocated on the receiver, but the 
 |          pointers to data refer to the instrument
 |
 *=======================================================*/

#include "CSTypes.h"

/*============================================================*
    Visual C++ specific
    MSVC should be defined
    WIN32 will be defined
 *============================================================*/
#ifdef MSVC 

#define CACHE_LINE_SIZE 32
// warning for uninstantiated inline functions
#pragma warning(disable:4514 4512 4201)
#define BEGIN_OVER_THE_WIRE 
#define END_OVER_THE_WIRE
#endif



/*============================================================*
    Borland specific
    BCB should be defined
    WIN32 will be defined
 *============================================================*/
#ifdef BCB
#endif



/*============================================================*
    WindRiver will define _DIAB_TOOL
    G4 should be defined
 *============================================================*/
#ifdef _DIAB_TOOL
  #ifndef G4
    #define G4
  #endif

  #define BEGIN_OVER_THE_WIRE #pragma pack(1,8,1)
  #define END_OVER_THE_WIRE #pragma pack(0,0,0)
  #define CACHE_LINE_SIZE 32
  #define _T(a) a
#endif



/*============================================================*
    Unix specific
    UNIX should be defined
 *============================================================*/
#ifdef UNIX
#define BEGIN_OVER_THE_WIRE
#define END_OVER_THE_WIRE
#endif



/*============================================================*
    Linux specific
    LINUX should be defined
 *============================================================*/
#ifdef LINUX
#define CACHE_LINE_SIZE 32
#define BEGIN_OVER_THE_WIRE 
#define END_OVER_THE_WIRE
#endif



#endif  // CompilerSpecific_H
