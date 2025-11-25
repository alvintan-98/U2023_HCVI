// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
#if !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)
#define AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_

// This file (and therefore these #include's)
// are common to all of the ".cpp" files in this directory.
#include "MSVSDefs.h"

#ifdef WIN32

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef WINVER				// Allow use of features specific to Windows 95 and Windows NT 4 or later.
#define WINVER 0x0500		// Change this to the appropriate value to target Windows 98 and Windows 2000 or later.
#endif

// Insert your headers here
#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>
#include <afxtempl.h>

// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // WIN32

// This file (and therefore these #include's)
// are common to all of the ".cpp" files in this directory.
#include "TestExecApi.h"
#include "DPCChecker.h"
#include "CheckDPC.h"

#include "LbSupport.h"

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif

#endif // !defined(AFX_STDAFX_H__1BE33BC5_FA7C_11D3_BB84_00D0B71CA8E6__INCLUDED_)

