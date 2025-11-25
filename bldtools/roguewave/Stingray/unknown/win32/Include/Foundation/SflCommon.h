/////////////////////////////////////////////////////////////////////////////
// SflCommon.h : SFL macros and utility classes
//
// Stingray Foundation Library
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
//
// Author:       Gilberto Araya
// Description:  SFL utility classes
//

#pragma once

#ifndef __SFLCOMMON_H__
#define __SFLCOMMON_H__


#if !defined(_SFL)
#define _SFL
#endif

#ifndef _WIN64
#if !defined(_X86_)
#define _X86_
#endif	// !_X86_
#else
#if !defined(_IA64_)
#define _IA64_
#endif // !_IA64_
#endif // _WIN64

#if defined(_UNICODE) && !defined(UNICODE)
#define UNICODE _UNICODE
#endif
#if !defined(_UNICODE) && defined(UNICODE)
#define _UNICODE UNICODE
#endif

//////////////////////////////////////////////////////////////
// If _AFX defined, assume _SFL_MFC_SUPPORT is desired.

#ifndef _SFL_MFC_SUPPORT
#ifdef _AFX
#define _SFL_MFC_SUPPORT
#endif
#endif

#if defined(_ATL) && !defined(_SFL_NO_ATL)
#define _SFL_ATL_SUPPORT
#endif
#if defined(_SFL_ATL_SUPPORT) && defined(_SFL_NO_ATL)
#undef _SFL_ATL_SUPPORT
#endif

//////////////////////////////////////////////////////////////
// Include version info and autolink pragmas
#include <Foundation\SflVersion.h>

//////////////////////////////////////////////////////////////
// Produce rror if trying to compile with old Common and MVC
// headers

#if defined(_CMN_VER)
#if (_CMN_VER != 0x0FFF)
#error SFL cannot be compiled with older versions of the Stingray Common library. Check your include path.
#endif
#endif

#if defined(_MVC_VER)
#if (_MVC_VER != 0x0FFF)
#error SFL cannot be compiled with older versions of the Stingray MVC library. Check your include path.
#endif
#endif

//////////////////////////////////////////////////////////////
// Define sfl abbreviation for stingray::foundation namespace

namespace stingray {
namespace foundation {
};
};

#ifndef _SFL_NO_NAMESPACE_ABBREVIATION
namespace sfl=stingray::foundation;
#endif

#include <stdarg.h>
#include <windef.h>
#if _MSC_VER > 1100
#include <basetsd.h>
#endif
#include <winbase.h>
#include <winuser.h>

// Debugging support
// Debug macros automatically nooped in release mode
#include <crtdbg.h>

//#if !defined(_AFX) || !defined(_WTL_VER)
//#if defined(_SFL_MFC_SUPPORT)
//#undef _SFL_MFC_SUPPORT
//#endif
//#endif

#ifdef _SFLDLL

#include <Foundation\SflDll.h>

#ifdef _SFLDLL_IMPL
#define SFLAPI  __declspec(dllexport)
#else
#define SFLAPI	__declspec(dllimport)
#endif

#else

#define SFLAPI

#endif


// ***********************************************************
// *
// *  BuildWizard preliminary includes
// *
// ***********************************************************

#if !defined(__SFL_BWDEFINES_H) && !defined(_SFLBWCONFIG_H_)
#include "foundation\BWDef.h"
#endif //__SFL_BWDEFINES_H


/////////////////////////////////////////////////////////////////////////////
// VC++ version check for SFL XML Support

#if defined(_SFL_MFC_SUPPORT) && defined(SFL_BLD_XMLSERCORE)

// Selecting this option requires VC 6.0 or later
#if (_MFC_VER < 0x0600)
#error The XML Serialization feature requires Visual C++ 6.0 or higher. Stopping Compilation!
#endif	// _MFC_VER

#endif // _SFL_MFC_SUPPORT && SFL_BLD_XMLSERCORE
//
/////////////////////////////////////////////////////////////////////////////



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
// Custom Messages

#ifndef SFL_WM_USER
#define SFL_WM_USER   (WM_USER+1000)
#endif

#define WM_GETPRINTABLE                (SFL_WM_USER+1)
#define WM_UIUPDATE                    (SFL_WM_USER+2)
#define WM_CLOSE_PRINT_PREVIEW         (SFL_WM_USER+3)

/////////////////////////////////////////////////////////////////////////////
// Macros

#define MESSAGE_HANDLER_DELEGATE(msg, func) \
	if(uMsg == msg) \
	{ \
		lResult = func(uMsg, wParam, lParam, bHandled); \
	}


#if (_WIN32_IE >= 0x0400)
#define ICC_ALL 0x2FFF
#else
#define ICC_ALL 0x4FF
#endif


#ifndef GET_X_LPARAM
#define GET_X_LPARAM(lp)   ((int)(short)LOWORD(lp))
#endif
#ifndef GET_Y_LPARAM
#define GET_Y_LPARAM(lp)   ((int)(short)HIWORD(lp))
#endif


// Define min and max template functions

template<class _Ty> inline
const _Ty& _SFLMIN(const _Ty& _X, const _Ty& _Y)
{
	return (_Y < _X ? _Y : _X);
}

template<class _Ty> inline
const _Ty& _SFLMAX(const _Ty& _X, const _Ty& _Y)
{
	return (_X < _Y ? _Y : _X);
}

#endif __SFLCOMMON_H__
