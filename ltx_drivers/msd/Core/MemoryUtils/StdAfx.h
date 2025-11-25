// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__644D6062_5468_4FD6_9EDD_C56BD3CCFF12__INCLUDED_)
#define AFX_STDAFX_H__644D6062_5468_4FD6_9EDD_C56BD3CCFF12__INCLUDED_

#ifdef WIN32

#ifndef WINVER				
#define WINVER 0x0500		// Allow use of features specific to Windows 2000 or later
#endif

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#define _AFXDLL
#include <afx.h>
#undef _AFXDLL
//#include <afxwin.h>         // MFC core and standard components
//#include <afxext.h>         // MFC extensions
//#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
//#ifndef _AFX_NO_AFXCMN_SUPPORT
//#include <afxcmn.h>			// MFC support for Windows Common Controls
//#endif // _AFX_NO_AFXCMN_SUPPORT
//
//#include <iostream>

// TODO: reference additional headers your program requires here

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.


#endif // WIN32

#endif // !defined(AFX_STDAFX_H__644D6062_5468_4FD6_9EDD_C56BD3CCFF12__INCLUDED_)

