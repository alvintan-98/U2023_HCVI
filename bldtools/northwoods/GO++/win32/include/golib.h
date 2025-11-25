/*
 *  Copyright © Northwoods Software Corporation, 1995-2002. All Rights
 *  Reserved.
 *
 *  Restricted Rights: Use, duplication, or disclosure by the U.S.
 *  Government is subject to restrictions as set forth in subparagraph
 *  (c) (1) (ii) of DFARS 252.227-7013, or in FAR 52.227-19, or in FAR
 *  52.227-14 Alt. III, as applicable.
 *
 *  This software is proprietary to and embodies the confidential
 *  technology of Northwoods Software Corporation. Possession, use, or
 *  copying of this software and media is authorized only pursuant to a
 *  valid written license from Northwoods or an authorized sublicensor.
 */

// golib.h

// Include this file one time in a project to pull in the
// appropriate GO library

#ifndef _GOLIB_H_
#define _GOLIB_H_

#ifdef _WIN32

#define  _LIBROOT "go32"

#ifdef _AFXDLL
    #define _LIBAFXDLL "a"
    #define _LIBAFXDLLX "MFC DLL, "
#else
    #define _LIBAFXDLL "s"
    #define _LIBAFXDLLX "Static MFC, "
#endif

#ifdef _UNICODE
    #define _LIBUNICODE "u"
    #define _LIBUNICODEX "Unicode, "
#else
    #define _LIBUNICODE ""
    #define _LIBUNICODEX "MBCS, "
#endif

#ifdef _DEBUG
    #define _LIBDEBUG "d"
    #define _LIBDEBUGX "Debug Mode"
#else
    #define _LIBDEBUG "r"
    #define _LIBDEBUGX "Release Mode"
#endif

#define _GOLIBNAME _LIBROOT _LIBAFXDLL _LIBUNICODE _LIBDEBUG

#pragma comment(lib, _GOLIBNAME)
#pragma message( "Will link with GO++ library named: " _GOLIBNAME " (" _LIBAFXDLLX _LIBUNICODEX _LIBDEBUGX ")" )

#endif  // _WIN32

#endif  // _GOLIB_H_
