// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
// Author: Daniel Jebaraj
//

// gxdtmpl.h : header file
//

#ifndef _GX_DTMPL_H__
#define _GX_DTMPL_H__

//
// GridMFC Extension DLL
// initialize declaration context
//

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

class CGXMultiDocTemplate : public CMultiDocTemplate
{
	DECLARE_DYNAMIC(CGXMultiDocTemplate)
public:
	CGXMultiDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass, CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);
	
	virtual CDocument* OpenDocumentFile(LPCTSTR lpszPathName,
	BOOL bMakeVisible);

};


class CGXSingleDocTemplate :public CSingleDocTemplate
{
	DECLARE_DYNAMIC(CGXSingleDocTemplate)
public:
	CGXSingleDocTemplate(UINT nIDResource, CRuntimeClass* pDocClass,
		CRuntimeClass* pFrameClass, CRuntimeClass* pViewClass);

	virtual CDocument* OpenDocumentFile(LPCTSTR lpszPathName,
	BOOL bMakeVisible);
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif //_GX_DTMPL_H__
