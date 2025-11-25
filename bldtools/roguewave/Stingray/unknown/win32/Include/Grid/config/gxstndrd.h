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
// Author: Stefan Hoenig
//

// gxstndrd.h : Generated Configuration Info for 
//                    configuration "gxstndrd"
//

// To automatically link your application with this configuration:
//
// Add 
// #include "config/gxstndrd.h" 
// before 
// #include "gxall.h" 
// in your application's stdafx.h file.

#ifndef _GXCONFIG_H_
#define _GXCONFIG_H_

#define _GXSTD		1	// This is an Objective Grid Standard Build

#ifdef _GXEXT
#undef _GXDLL
#define _GXDLL
#endif

/////////////////////////////////////////////////////////////////////////////
// Win32 libraries

//
// Automatic library inclusion macros that use the #pragma/lib feature
//
// Define _GXNOAUTOLIB when compiling OG so that it does
// not try and link to itself. -chicken and egg.
//
#if _MFC_VER >= 0x0300

#ifndef _GXNOAUTOLIB

	#ifndef _UNICODE
		#if !defined(_GXDLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90d.lib"
		#elif !defined(_GXDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90.lib"
		#elif !defined(_GXDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90ad.lib"
		#elif !defined(_GXDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90a.lib"
		#elif defined(_GXDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90asd.lib"
		#elif defined(_GXDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90as.lib"
		#elif defined(_GXDLL) && !defined(_AFXDLL)
			#error _GXDLL is defined but _AFXDLL is not. You must define both.
		#endif
	#else
		#if !defined(_GXDLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90ud.lib"
		#elif !defined(_GXDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90u.lib"
		#elif !defined(_GXDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90aud.lib"
		#elif !defined(_GXDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90au.lib"
		#elif defined(_GXDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90asud.lib"
		#elif defined(_GXDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _GXAUTOLIBNAME "og90asu.lib"
		#elif defined(_GXDLL) && !defined(_AFXDLL)
			#error _GXDLL is defined but _AFXDLL is not. You must define both.
		#endif
	#endif

	#pragma comment(lib, _GXAUTOLIBNAME)

	// You may turn off OG specific compilation messase
	// by adding _GXNOMSG to your C/C++ settings.
	#ifndef _GXNOMSG
		#pragma message( "Objective Grid will automatically link with " _GXAUTOLIBNAME )
	#endif

#else

#define _GXAUTOLIBNAME ""

#if !defined(_GXBUILD) && !defined(_GXNOMSG)
	#pragma message( "Automatic Linking for Objective Grid libraries is turned off." )
#endif

#endif // _GXNOAUTOLIB

#endif // MFC_VER

#endif // _GXCONFIG_H_

