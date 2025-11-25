/////////////////////////////////////////////////////////////////////////////
//@doc 
//@module SflVersion.h | Version information and automatic linking settings.
// 
// Stingray Foundation Library
// Copyright (C) 2000 Stingray Software, Inc.
// All rights reserved.
// 
// This source code is only intended as a supplement to the Stingray
// Foundation Library and related electronic documentation provided with
// the library. See these sources for detailed information regarding the
// product.
// 
// Author: GF
// <nl>Created: 1/00
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once

#ifndef __SFLVERSION_H__
#define __SFLVERSION_H__

#ifndef _SFL_MFC_SUPPORT
#ifdef _AFX
#define _SFL_MFC_SUPPORT
#endif
#endif

/////////////////////////////////////////////////////////////////////////////
// Master version number

#define _SFL_VER 0x0200

#ifndef _SFLNOAUTOLIB

// If a custom autolink was used, do not bother with the defaults
#ifndef SFL_CUSTOM_AUTOLINK


	#ifndef _SFL_MFC_SUPPORT // Auto link options for ATL compatible builds
		#ifndef _UNICODE
			#if !defined(_SFLDLL) && defined(_DEBUG) 
				#define _SFLAUTOLIBNAME "sfl20wd.lib"
			#elif !defined(_SFLDLL) && !defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20w.lib"
			#elif defined(_SFLDLL) && defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20wsd.lib"
			#elif defined(_SFLDLL) && !defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20ws.lib"
			#endif
		#else
			#if !defined(_SFLDLL) && defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20wud.lib"
			#elif !defined(_SFLDLL) && !defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20wu.lib"
			#elif defined(_SFLDLL) && defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20wsud.lib"
			#elif defined(_SFLDLL) && !defined(_DEBUG)
				#define _SFLAUTOLIBNAME "sfl20wsu.lib"
			#endif
		#endif // _UNICODE		
	#else // Auto link options for MFC compatible library builds
		#ifndef _UNICODE
				#if !defined(_SFLDLL) && !defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20d.lib"
				#elif !defined(_SFLDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20.lib"
				#elif !defined(_SFLDLL) && defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20ad.lib"
				#elif !defined(_SFLDLL) && defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20a.lib"
				#elif defined(_SFLDLL) && defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20asd.lib"
				#elif defined(_SFLDLL) && defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20as.lib"
				#elif defined(_SFLDLL) && !defined(_AFXDLL)
					#error _SFLDLL is defined but _AFXDLL is not. You must define both.
				#endif
		#else
				#if !defined(_SFLDLL) && !defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20ud.lib"
				#elif !defined(_SFLDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20u.lib"
				#elif !defined(_SFLDLL) && defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20aud.lib"
				#elif !defined(_SFLDLL) && defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20au.lib"
				#elif defined(_SFLDLL) && defined(_AFXDLL) && defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20asud.lib"
				#elif defined(_SFLDLL) && defined(_AFXDLL) && !defined(_DEBUG)
					#define _SFLAUTOLIBNAME "sfl20asu.lib"
				#elif defined(_SFLDLL) && !defined(_AFXDLL)
					#error _SFLDLL is defined but _AFXDLL is not. You must define both.
				#endif
		#endif //_UNICODE
	#endif // _SFL_MFC_SUPPORT


#endif	// SFL_CUSTOM_AUTOLINK


#ifdef _SFLAUTOLIBNAME
	// You may turn off SFL specific compilation message
	// by adding _SFLNOMSG to your C/C++ settings.
	#ifndef _SFLNOMSG
		#pragma message("SFL will automatically link with " _SFLAUTOLIBNAME)
	#endif //_SFLNOMSG

	#pragma comment(lib, _SFLAUTOLIBNAME)
#else
	#pragma message("Warning: Unable to link with any SFL library!")
#endif // _SFLAUTOLIBNAME

#endif // _SFLNOAUTOLIB

#endif // __SFLVERSION_H__

/////////////////////////////////////////////////////////////////////////////
