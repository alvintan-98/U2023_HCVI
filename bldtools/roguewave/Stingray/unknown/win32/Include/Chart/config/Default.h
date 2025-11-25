// 
// Stingray Software Extension Classes
// Copyright (C) 1998 Stingray Software Inc.
// All Rights Reserved
// 
// This source code is only intended as a supplement to the
// Stingray Extension Class product.
// See the SEC help files for detailed information
// regarding using SEC classes.
// 
//  Author:			Mark Isham
//  Description:	Build Wizard configuration template
//  Created:		Jan 1998
//
//

// Default.h : Generated Configuration Info for 
//                    configuration "Default"
//

// To automatically link your application with this configuration:
//
// Add 
// #include "chart/config/Default.h" 
// before 
// #include "chart\ochart.h" 
// in your application's stdafx.h file.

#ifndef _OCBWCONFIG_H_
#define _OCBWCONFIG_H_

/////////////////////////////////////////////////////////////////////////////
// Win32 libraries

//
// Automatic library inclusion macros that use the #pragma/lib feature
//
// Define _OCNOAUTOLIB when compiling SEC so that it does
// not try and link to itself. -chicken and egg.
//
#ifndef _OCNOAUTOLIB

#if _MFC_VER > 0x0200		// 32 bit only!

	// This file is used to autolink a custom build configuration. Do not 
	// include more than 1 custom autolink.
	#ifdef OC_CUSTOM_AUTOLINK
	#pragma message("Error, including more than 1 autolink header.")
	#endif

	// Define this preprocessor such that secver.h knows not to use the
	// default autolink information
	#define OC_CUSTOM_AUTOLINK

	#ifndef _UNICODE
		#if !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61d.lib"
		#elif !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61ad.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61a.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61asd.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61as.lib"
		#elif defined(_OBJCHART_DLL) && !defined(_AFXDLL)
			#error _OBJCHART_DLL is defined but _AFXDLL is not. You must defined both.
		#endif
	#else
		#if !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61ud.lib"
		#elif !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61u.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61aud.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61au.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61asud.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC61asu.lib"
		#elif defined(_OBJCHART_DLL) && !defined(_AFXDLL)
			#error _OBJCHART_DLL is defined but _AFXDLL is not. You must defined both.
		#endif
	#endif
#endif // 32-bit only

#endif // _OCNOAUTOLIB

// If using the autolink, also add any preprocessor defines that are unique
// to this configuration
#ifdef OC_CUSTOM_AUTOLINK

#ifndef _OCNOAUTOLIB
#define _OCNOAUTOLIB
#endif

#ifndef _OC_XMLSERIALIZE_
#define _OC_XMLSERIALIZE_
#endif



#pragma message("Objective Chart autolink configuration: Default")

#endif

#endif // _OCBWCONFIG_H_

