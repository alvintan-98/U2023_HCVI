// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//
#ifdef _AFXDLL // Cannot be used under Solaris

#if !defined(AFX_STDAFX_H__20EAA595_FC13_11D3_BB84_00D0B71CA8E6__INCLUDED_)
#define AFX_STDAFX_H__20EAA595_FC13_11D3_BB84_00D0B71CA8E6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#ifndef WINVER				// Allow use of features specific to Windows 95 and Windows NT 4 or later.
#define WINVER 0x0500		// Change this to the appropriate value to target Windows 98 and Windows 2000 or later.
#endif

// Insert your headers here
#define WIN32_LEAN_AND_MEAN		// Exclude rarely-used stuff from Windows headers

#include <afx.h>
#include <afxtempl.h>

#include <afxcmn.h>			// MFC support for Windows Common Controls

// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__20EAA595_FC13_11D3_BB84_00D0B71CA8E6__INCLUDED_)

#endif //_AFXDLL
