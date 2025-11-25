// stdafx.h : include file for standard system include files,
//  or project specific include files that are used frequently, but
//      are changed infrequently
//

#if !defined(AFX_STDAFX_H__2601F423_090E_4BA2_8592_6BDE79530B5E__INCLUDED_)
#define AFX_STDAFX_H__2601F423_090E_4BA2_8592_6BDE79530B5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define VC_EXTRALEAN		// Exclude rarely-used stuff from Windows headers

#include <afxwin.h>         // MFC core and standard components
#include <afxext.h>         // MFC extensions
//#include <afxdisp.h>        // MFC Automation classes
#include <afxdtctl.h>		// MFC support for Internet Explorer 4 Common Controls
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>			// MFC support for Windows Common Controls
#endif // _AFX_NO_AFXCMN_SUPPORT

#define WM_ADD_TEXT_TO_LOG      WM_USER + 1001
#define WM_ADD_SML_TO_LOG       WM_USER + 1002

#define HSMS_LINUX

#define COLOR_DEFAULT    RGB(0, 0, 0)       // Colour default value.
#define COLOR_OUT_P      RGB(255, 0, 255)   // Colour for output primary messages.
#define COLOR_OUT_S      RGB(128, 0, 128)   // Colour for output secondary messages.
#define COLOR_IN_P       RGB(0, 0, 255)     // Colour for input primary messages.
#define COLOR_IN_S       RGB(0, 0, 128)     // Colour for input secondary messages.
#define COLOR_UNSUCCESS  RGB(255, 0, 0)       // Colour for unsuccessfully sent messages.
#define COLOR_ERROR      RGB(255, 0, 0)     // Colour for errors.
#define COLOR_DIAGNOSTIC RGB(0, 128, 0)     // Colour for diagnostic text.

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_STDAFX_H__2601F423_090E_4BA2_8592_6BDE79530B5E__INCLUDED_)
