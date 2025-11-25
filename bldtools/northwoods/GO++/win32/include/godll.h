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

// Do not use the standard AFX_EXT_CLASS definition for compiling Go as Extension DLL
//////////////////////////////////////////////////////////////////////////////////////

#ifndef _GODLLBUILDSETTINGS_
#define _GODLLBUILDSETTINGS_

// Enable other configurations to compile, define as empty
#undef CLASS_DECL_GODLL
#define CLASS_DECL_GODLL

////////////////////////////////////////////////////////////////////////////
// Jake, 
// the Project Settings and Configurations stay the same as before.
// So, remove any _AFXEXT precompiler directives from your configurations if
// they were not there before (you started adding DLL build support).
// Create a New (Sub)-project containing the DLL settings (Like I did)
// I think its best to start from the Project Wizard and choose MFC extension DLL.
// Add all the include and source files to the project.
// remove the wizard-generated file which contains the dllmain entry function.
// Change all stdAfx.h includes to GostdAfx.h includes. 
// Gert.
////////////////////////////////////////////////////////////////////////////

// Building the GO++ DLL, export the class definitions
#ifdef _GOBUILDDLL
	// NOTE: Always define _AFXDLL and _AFXEXT !!
	#ifndef _AFXDLL 
		#pragma message ("GO++ specific: If you intend to build GO++ as a DLL, _AFXDLL and _AFXEXT precompiler directives must also be set!")
		#error GO++ specific: error in precompiler directives
	#endif _AFXDLL
	#ifndef _AFXEXT
		#pragma message ("GO++ specific: If you intend to build GO++ as a DLL, _AFXDLL and _AFXEXT precompiler directives must also be set!")
		#error GO++ specific: error in precompiler directives
	#endif _AFXEXT
 #undef CLASS_DECL_GODLL
 #define CLASS_DECL_GODLL __declspec(dllexport)
 #undef DECLARE_SERIAL_EXTDLL
 #include <afxWin.h>
 #define DECLARE_SERIAL_EXTDLL(class_name)	\
	_DECLARE_DYNCREATE(class_name)			\
	__declspec(dllexport) friend CArchive& AFXAPI	\
	operator>>(CArchive& ar, class_name* &pOb);
#endif

// Use GO++ as a DLL, import the class definitions
#ifdef _USE_GODLL
	// NOTE: Sometimes it is possible to export functions imported from another DLL
	// I think this remains possible with these settings.
	#ifdef _GOBUILDDLL
	#pragma message ("GO++ specific: You cannot define _GOBUILDDLL and _USE_GODLL simultaneously!")
	#error GO++ specific: error in precompiler directives	
	#endif _GOBUILDDLL
	#ifndef _AFXDLL
	#pragma message ("GO++ specific: If you intend to use GO++ in its DLL form, the _AFXDLL precompiler directive must also be set!")
	#error GO++ specific: error in precompiler directives
	#endif _AFXDLL
	// NOTE: I am not sure about this situation. Maybe some developer may want to do something special here.
	// I do not give an error here, maybe a warning would be better?
	#ifdef _AFXEXT
	#pragma message ("GO++ specific: You can build a MFC extension DLL which uses the GO++ DLL but the GO++ functions are imported and NOT exported in this DLL! Possibility of inconsistent dll linkage!")
	#endif _AFXEXT
 #undef CLASS_DECL_GODLL
 #define CLASS_DECL_GODLL  __declspec(dllimport)
 #undef DECLARE_SERIAL_EXTDLL
 #include <afxWin.h>
 #define DECLARE_SERIAL_EXTDLL(class_name)	\
	_DECLARE_DYNCREATE(class_name)			\
	__declspec(dllimport) friend CArchive& AFXAPI	\
	operator>>(CArchive& ar, class_name* &pOb);
#endif

// Enable other configurations to compile as before
#ifndef _USE_GODLL
#ifndef _GOBUILDDLL
#undef DECLARE_SERIAL_EXTDLL
#include <afxWin.h>
#define DECLARE_SERIAL_EXTDLL(class_name)	\
	DECLARE_SERIAL(class_name)
#endif // _GOBUILDDLL
#endif // _USE_GODLL

#endif // _GODLLBUILDSETTINGS_
