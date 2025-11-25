// This is a part of the Objective Grid Pro C++ Library.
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
// "gxrddoc.h" : interface of the CGXExcelReadDoc class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef _GX_RD_DC_H__
#define _GX_RD_DC_H__

#ifndef _GX_DCADPT_H__
#include "grid\gxdcadpt.h"
#endif //_GX_DCADPT_H__

#include "grid\gxextb.h"

//
// GridMFC Extension DLL
// initialize declaration context
//

#if	defined(_GXDLL) && !defined(_GXNOEXTSTATE) 
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

class CGXExcelReadDoc : public CGXDocument, public CGXExcelDocAdapter
{
protected: // create from serialization only
	CGXExcelReadDoc();
	DECLARE_SERIAL(CGXExcelReadDoc)
// Attributes
public:

// Operations
public:
	BOOL OnOpenDocument(LPCTSTR pszPathName);
	BOOL OnSaveDocument(LPCTSTR pszPathName);
	BOOL CanCloseFrame(CFrameWnd* pFrame);

	virtual BOOL BaseOnOpenDocument(LPCTSTR lpszPathName);
	virtual BOOL SaveModified();

// access
	CGXExTabWndMgr* GetExTabManager();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXExcelReadDoc)
	public:
	virtual BOOL OnNewDocument();
	//}}AFX_VIRTUAL
	
	virtual void Serialize(CArchive& ar);
	virtual void WorkBookSerialize(CArchive& ar);
		
// Implementation
public:
	virtual ~CGXExcelReadDoc();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

protected:
	CString m_strFilePath;
	
	// Generated message map functions
protected:
	//{{AFX_MSG(CGXExcelReadDoc)
		// NOTE - the ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//
// GridMFC extension DLL
// reset declaration context
//

#if !defined(_GXNOEXTSTATE) 
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR
#endif

#endif //_GX_RD_DC_H__
