/////////////////////////////////////////////////////////////////////////////
//@doc 
//@module OdVersion.h | Version information and automatic linking settings.
// 
// Objective Diagram<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
// 
// This source code is only intended as a supplement to the Objective 
// Diagram User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Diagram product.
// 
// Author: Jeff Boenig
// <nl>Created: 8/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODVERSION_H__
#define __ODVERSION_H__

/////////////////////////////////////////////////////////////////////////////
// Master version number

#define _OV_VER 0x0711	// Objective Views 7.11

/////////////////////////////////////////////////////////////////////////////
// Automatic library inclusion macros that use the #pragma/lib feature

#if (_MFC_VER > 0x0700)
	// If you get this warning message, call Stingray for an update to
	// Objective Views that is compatible with this version of MFC.
	#pragma message("Warning! This release of Objective Views is not supported with versions")
	#pragma message("         of MFC newer than 7.00. Contact Roguewave Software to obtain an update.")
#endif

#ifndef _OVNOAUTOLIB

	#ifndef _UNICODE
		#if !defined(_OVDLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711d.lib"
		#elif !defined(_OVDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711.lib"
		#elif !defined(_OVDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711ad.lib"
		#elif !defined(_OVDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711a.lib"
		#elif defined(_OVDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711asd.lib"
		#elif defined(_OVDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711as.lib"
		#elif defined(_OVDLL) && !defined(_AFXDLL)
			#error _OVDLL is defined but _AFXDLL is not. You must define both.
		#endif
	#else
		#if !defined(_OVDLL) && !defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711ud.lib"
		#elif !defined(_OVDLL) && !defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711u.lib"
		#elif !defined(_OVDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711aud.lib"
		#elif !defined(_OVDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711au.lib"
		#elif defined(_OVDLL) && defined(_AFXDLL) && defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711asud.lib"
		#elif defined(_OVDLL) && defined(_AFXDLL) && !defined(_DEBUG)
			#define _OVAUTOLIBNAME "OV711asu.lib"
		#elif defined(_OVDLL) && !defined(_AFXDLL)
			#error _OVDLL is defined but _AFXDLL is not. You must define both.
		#endif
	#endif

#ifdef _OVAUTOLIBNAME
	// You may turn off OV specific compilation message
	// by adding _OVNOMSG to your C/C++ settings.
	#ifndef _OVNOMSG
		#pragma message("Objective Views will automatically link with " _OVAUTOLIBNAME)
	#endif //_OVNOMSG

	#pragma comment(lib, _OVAUTOLIBNAME)
#else
	#pragma message("Warning: Unable to link with any Objective Views library!")
#endif // _OVAUTOLIBNAME

#endif // _OVNOAUTOLIB

#endif // __ODVERSION_H__

/////////////////////////////////////////////////////////////////////////////
