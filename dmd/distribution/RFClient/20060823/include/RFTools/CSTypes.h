#ifndef CSTypes_H
#define CSTypes_H

/*=======================================================*
 |                                                       |
 |  Copyright (C) 2000, Modulation Instruments, Inc.     |
 |  7606 N Union Blvd                                    |
 |  Colorado Springs, CO 80920                           |
 |                                                       |
 |  All rights reserved.                                 |
 |  The source code contained in this file is a          |
 |  proprietary trade secret of Modulation Instruments   |
 |  No part of this program may be copied,               |
 |  transmitted, or duplicated by any means without      |
 |  prior written approval of Modulation Instruments     |
 |                                                       |
 *=======================================================*/

#include <float.h>

typedef unsigned char       CSByte;

typedef unsigned char       CSUInt8;
typedef unsigned short      CSUInt16;
typedef unsigned long       CSUInt32;
#if defined WIN32 | defined CS_OS_WIN32
  typedef unsigned __int64  CSUInt64;
  typedef __int64          CSInt64;
#else
  typedef unsigned long long  CSUInt64;
  typedef signed long long  CSInt64;
#endif

typedef signed char         CSInt8;
typedef signed short        CSInt16;
typedef signed long         CSInt32;

typedef float               CSFloat32;
typedef double              CSFloat64;

typedef long                CSBoolean;

static const CSBoolean CS_TRUE = 1;
static const CSBoolean CS_FALSE = 0;

#define CHAR_SIZE 1

#if CHAR_SIZE == 1
typedef char   CSChar;
#define CSstrcpy(a,b)       strcpy((a),(b))
#define CSstrcmp(a,b)       strcmp((a),(b))
#define CSstrncmp(a,b,c)    strncmp((a),(b),(c))
#define CSstrncpy(a,b,c)    strncpy((a),(b),(c))
#define CSstrlen(a)         strlen((a))
#define CSstrstr(a,b)       strstr((a),(b))
#define CSstrchr(a,b)       strchr((a),(b))
#define CSstrcat(a,b)       strcat((a),(b))
#else
typedef short   CSChar;
#define CSstrcpy(a,b)       wcscpy((a),(b))
#define CSstrcmp(a,b)       wcscmp((a),(b))
#define CSstrncmp(a,b,c)    wcsncmp((a),(b),(c))
#define CSstrncpy(a,b,c)    wcsncpy((a),(b),(c))
#define CSstrlen(a)         wcslen((a))
#define CSstrstr(a,b)       wcsstr((a),(b))
#define CSstrchr(a,b)       wcschr((a),(b))
#define CSstrcat(a,b)       wcscat((a),(b))
#endif

#define GOOD_STRING(a) ((a)?(a):"(NULL)")

#ifndef NULL
#define NULL 0
#endif

#ifdef MSVC
    #pragma warning(disable:4514)
#endif

#define INTERNAL_USE_FILE
#define BEGIN_INTERNAL_USE
#define END_INTERNAL_USE

// by doing this test, we can define CS_BUILD_INFO from a makefile instead
#ifndef CS_BUILD_INFO
#define CS_BUILD_INFO __DATE__ " " __TIME__
#endif

#endif
