///////////////////////////////////////////////////////////////////////////////
// Stingray Software Extension Classes
// Copyright © 1999, 2002 Rogue Wave Software Inc.  
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//


#ifndef __SECAH_APPINFO_H_
#define __SECAH_APPINFO_H_

#ifndef __AFXWIN_H__
	#error include 'stdafx.h' before including this file for PCH
#endif

#include "toolkit\ActvHost\ahostres.h"       // main symbols

//
// SEC Extension DLL
// Initialize declaration context
//
#ifdef _SECDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    SEC_DATAEXT
#endif //_SECDLL

#define  ID_PICKED_TOOL0	 44444
#define  ID_PICKED_TOOL_MAX  ID_PICKED_TOOL0 + 100

enum { DForms_CustomWnd1,
	   DForms_CustomWnd2,
	   DForms_ScriptedWnd,
	   DForms_NoOfWndTypes };

/////////////////////////////////////////////////////////////////////////////
extern const GUID CDECL _tlid;
extern const WORD _wVerMajor;
extern const WORD _wVerMinor;

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif 		//  __SECAH_APPINFO_H_
