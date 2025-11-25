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

// goautolayoutlib.h

// Include this file one time in a project to pull in the
// appropriate GO AutoLayout library

#ifndef _GOAUTOLAYOUTLIB_H_
#define _GOAUTOLAYOUTLIB_H_

#ifdef _WIN32

#define  _AUTOLAYOUTLIBROOT "go32layout"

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

#define _GOAUTOLAYOUTLIBNAME _AUTOLAYOUTLIBROOT _LIBAFXDLL _LIBUNICODE _LIBDEBUG

#pragma comment(lib, _GOAUTOLAYOUTLIBNAME)
#pragma message( "Will link with GO++ AutoLayout library named: " _GOAUTOLAYOUTLIBNAME " (" _LIBAFXDLLX _LIBUNICODEX _LIBDEBUGX ")" )

#endif  // _WIN32

#endif  // _GOAUTOLAYOUTLIB_H_
