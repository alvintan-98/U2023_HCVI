// Otlbase.h
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All Rights Reserved

#ifndef __OTLBASE_H__
#define __OTLBASE_H__

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#ifdef _ATL_VER 
#if (_ATL_VER < 0x0300)		
#error The Objective Toolkit PRO ATL components require VC++ 6.0 and ATL version 3.0 or higher. Stopping compilation!
#endif	//_ATL_VER < 0x0300
#endif	//_ATL_VER

#ifndef _ATL_NO_DEBUG_CRT
	#include <crtdbg.h>
#endif


// OTL Version information

#if !defined(_OTL)
#define _OTL
#endif

#if !defined(OTL_VER)
#define OTL_VER 0x0200
#endif

#define OTL_VER_MAJOR	HIBYTE(OTL_VER)
#define OTL_VER_MINOR	LOBYTE(OTL_VER)

// Legacy
#define STINGRAY_OTLVER OTL_VER

/////////////////////////////////////////////////////////////////////////////
// Win64 compatibility
#ifndef SEC_IA64_TYPES
#define SEC_IA64_TYPES

#ifdef _WIN64

typedef INT_PTR SEC_INT, *SEC_PINT;
typedef UINT_PTR SEC_UINT, *SEC_PUINT;
typedef ULONG_PTR SEC_ULONG, *SEC_PULONG;
typedef LONG_PTR SEC_LONG, *SEC_PLONG;
typedef DWORD_PTR SEC_DWORD, *SEC_PDWORD;

#else	//WIN32

typedef int SEC_INT, *SEC_PINT;
typedef unsigned int SEC_UINT, *SEC_PUINT;
typedef unsigned long SEC_ULONG, *SEC_PULONG;
typedef long SEC_LONG, *SEC_PLONG;
typedef unsigned long SEC_DWORD, *SEC_PDWORD;

#endif	//_WIN64

#endif	//SEC_IA64_TYPES

#ifdef _WIN64
// STL causes numerous truncation warnings. Ignore these till an updated version of the SDK is available
#pragma warning(disable : 4018 4146 4244)
#endif	//_WIN64

/////////////////////////////////////////////////////////////////////////////

#ifndef OTLASSERT
#define OTLASSERT(expr) _ASSERTE(expr)
#endif

namespace StingrayOTL
{
	inline int OtlRectWidth(const RECT& rect) { return rect.right - rect.left; }
	inline int OtlRectHeight(const RECT& rect) { return rect.bottom - rect.top; }
	inline int OtlRectWidth(LPCRECT prect) 
	{ 
		OTLASSERT(prect);
		return prect->right - prect->left; 
	}
	inline int OtlRectHeight(LPCRECT prect) 
	{ 
		OTLASSERT(prect);
		return prect->bottom - prect->top; 
	}


};	// namespace StingrayOTL

using namespace StingrayOTL;

#endif // __OTLBASE_H__
