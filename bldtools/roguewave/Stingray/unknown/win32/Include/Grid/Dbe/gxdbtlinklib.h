// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Arun Balasubramanyan
//

// gxdbtlinklib.h : header file
//

#ifndef _GXDBTLINKLIB
#define _GXDBTLINKLIB

// Link to the appropriate import lib.
// Only SPM naming convention is supported. For other conventions,
// manually change this file and replace the appropriate library names.

#if defined _AFXDLL & !defined _GXDLL
#error Linkage with DBTools not allowed in this configuration(Grid LIB/MFC DLL). Choose Grid DLL/MFC DLL or Grid LIB/MFC LIB.
#endif

#ifdef _AFXDLL

#ifndef _DEBUG
#define _RWCONFIG_4d
#pragma comment(lib, "dbt4d.lib")
#pragma comment(lib, "tls4d.lib")
#else			// _DEBUG
#define _RWCONFIG_7d
#pragma comment(lib, "dbt7d.lib")
#pragma comment(lib, "tls7d.lib")
#endif			// _DEBUG
#else			// !_AFXDLL
#ifndef _DEBUG
#define _RWCONFIG_4s
#pragma comment(lib, "dbt4s.lib")
#pragma comment(lib, "tls4s.lib")
#else			// _DEBUG
#define _RWCONFIG_7s
#pragma comment(lib, "dbt7s.lib")
#pragma comment(lib, "tls7s.lib")
#endif			// _DEBUG

#endif			// _AFXDLL

#endif //_GXDBTLINKLIB
