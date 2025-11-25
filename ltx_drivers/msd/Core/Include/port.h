/*
 * Copyright (c) 1999-2004 Ed Dean
 * All Rights Reserved
 *
 * This software has been provided as part of an overall software project
 * to StepTech Inc. of Hopkington Mass and LTX of Westwood Mass through a software license.
 *
 * This copyright may not be removed or altered in any way.
 */

#ifndef __port_h__
#define __port_h__


/* 2 Byte Consts useed to force CVI enums to 2 bytes */
#define TWOBYTECONST 31000  
#define MAXPATH      256

#ifdef WIN31
#define eFAR _far
#define eNEAR _near     
#define eHUGE _huge
#endif 

#ifdef _CVI_
#define MessageBox(a, b, c, d) printf("%s: '%s'\n", c, b)
#define wsprintf   sprintf
#endif 

#ifndef WIN31
/* ! WIN31 - Win 95, NT or CVI -- real 32 bit land */

#define eFAR /**/          
#define eNEAR /**/
#define eHUGE /**/

#define _fstrlen   strlen
#define _fstrcmp   strcmp
#define _fstricmp  strcmp
#define _fstrnicmp strncmp
#define _fstrcpy   strcpy
#define _fmemcpy   memcpy
#define _fstrncpy  strncpy
#define _fmemset   memset
#define _fmalloc   malloc
#define _ffree     free

#ifndef _CVI_
#define inp	       _inp
#define outp       _outp
#endif

#define farcalloc  calloc
#define farfree    free
#define farrealloc realloc

#endif /* ! WIN31 */

#ifndef WIN32
#define _stricmp   strcasecmp
#define _strnicmp  strncasecmp
#define _snprintf  snprintf
#define _vsnprintf vsnprintf
#define _strlen    strlen
#define __stdcall /**/
#define _stdcall  /**/
#define _strlwr   strlwr
#define _strupr   strupr
#define _strstr   strstr
#endif

//-----------------------------------------------------------------
// Linkage Specifications
#if defined(WIN31) || defined(_NI_mswin16_)

#ifdef WIN31
#define eEXPORT _far _pascal _export _loadds
#define eCDECL  _far _cdecl  _export _loadds

// Use this only for libraries that require
// support by WIN31 && CVI
// USE eINT only in the .h file!!

#define eINT             int

#endif

#ifdef _NI_mswin16_
#define eEXPORT PASCAL
#define eCDECL

// Use this only for libraries that require
// support by WIN31 && CVI
// USE eINT only in the .h file!!

#define eINT             short



#endif // _NI_mswin16_

#else
// Win 95 or NT, ! Win31 && ! CVI

//Gaa
//#define eEXPORT __stdcall
#define eCDECL  __cdecl

#define eEXPORT

// Use this only for libraries that require
// support by WIN31 && CVI
// USE eINT only in the .h file!!
#define eINT             int

#endif 

#ifdef WIN32
#define _dllapi(_x_)     _x_ eEXPORT
#define _dllvarg(_x_)    _x_ eCDECL
#define _helpapi(_x_)    _x_ eEXPORT          

#ifndef WINVER				
#define WINVER 0x0500		// Allow use of features specific to Windows 2000 or later
#endif

#else
#define _dllapi(_x_)     _x_ 
#define _dllvarg(_x_)    _x_ 
#define _helpapi(_x_)    _x_ 
#endif

typedef signed int a32BitLong;
typedef unsigned int a32BitULong;

#endif /* __port_h__ */
