// 
// Stingray Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.
// All Rights Reserved
// 
// This source code is only intended as a supplement to the
// Stingray Extension Class product.
// See the SEC help files for detailed information
// regarding using SEC classes.
// 
//
//  Author:	      Steve Danielson
//                Chuanzhong Zhu: Modified for Objective chart
//  Description:  Version information for Comon libraries
//  Created:      06/24/98/

#ifndef __OCVER_H__
#define __OCVER_H__

/////////////////////////////////////////////////////////////////////////////
// Master version number
/////////////////////////////////////////////////////////////////////////////

#define _OC_VER 0x0700 // Objective Chart 7.0

// Changes have been made to serialization since version 0 (beta)
#define _OCHART_FILE_VERSION 1

/////////////////////////////////////////////
// Extension DLL link management

#ifdef _OBJCHART_DLL

	#ifdef _OCBUILDLIB
		#define OC_DATA _declspec(dllexport)
	#else
		#define OC_DATA _declspec(dllimport)
	#endif

#endif

//
// Automatic library inclusion macros that use the #pragma/lib feature
//
// Define _OCCONFIGLIB when compiling OC so that it does
// not try and link to itself.
//
#ifndef _OCCONFIGLIB

	#ifndef _UNICODE
		#if !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70d.lib"
		#elif !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70ad.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70a.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70asd.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70as.lib"
		#elif defined(_OBJCHART_DLL) && !defined(_AFXDLL)
			#error _OBJCHART_DLL is defined but _AFXDLL is not. You must defined both.
		#endif
	#else
		#if !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70ud.lib"
		#elif !defined(_OBJCHART_DLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70u.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70aud.lib"
		#elif !defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70au.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70asud.lib"
		#elif defined(_OBJCHART_DLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OCAUTOLIBNAME "OC70asu.lib"
		#elif defined(_OBJCHART_DLL) && !defined(_AFXDLL)
			#error _OBJCHART_DLL is defined but _AFXDLL is not. You must defined both.
		#endif
	#endif


#pragma message("")
#pragma message("**********Objective Chart Message**********")
#pragma message("")

#if _MFC_VER >= 0x0410
  #pragma comment(lib, _OCAUTOLIBNAME)
  #pragma message("  Your application will automatically link with-> " _OCAUTOLIBNAME)
#else
  #pragma message("  You should link your application with-> " _OCAUTOLIBNAME)
#endif

#pragma message("")
#pragma message("**********Objective Chart Message**********")
#pragma message("")

#endif //_OCNOAUTOLIB
/////////////////////////////////////////////////////////////////////////////
// Standard preprocessor symbols if not already defined

// Common Library includes
// If OC is a DLL, then CMN must be a DLL
#ifdef _OBJCHART_DLL
	#ifndef _SFLDLL
		#define _SFLDLL
	#endif
#endif // _OBJCHART_DLL


#ifdef _USE_COMMON_

// version info
#include "Foundation\SflCommon.h"

#ifdef WIN32
#include "foundation\SflDef.h"
#endif

// resources
#include "Foundation\Sflres.h"


// All files are included here
// This file may be multiply included
// by other products that use SFL

//First Image
#include "Foundation\Image.h"

#endif//_USE_COMMON_

#endif // __OCVER_H__
