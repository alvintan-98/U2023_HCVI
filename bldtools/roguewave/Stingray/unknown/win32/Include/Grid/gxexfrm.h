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
// gxexfrm.h : interface of the CGXExcelChildFrame class
//
/////////////////////////////////////////////////////////////////////////////

#ifndef _GX_EX_FRM_H__
#define _GX_EX_FRM_H__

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


#include "grid\gxchfrm.h"

class CGXExcelChildFrame : public CGXWChildFrame
{
	DECLARE_DYNCREATE(CGXExcelChildFrame)
public:
	CGXExcelChildFrame();

// Attributes
public:

// Operations
public:

// Overrides
	virtual LRESULT InitNewHandler(WPARAM ui = 0, LPARAM l = 0);
	virtual LRESULT InitFromFileHandler(WPARAM wParam, LPARAM lParam);
	virtual void OnChangeInitTabCreateInfo(CGXTabCreateInfo*& pInfo);

	virtual void InsertWorkSheetHandler();
	virtual void DeleteWorkSheetHandler();

	virtual void HandleOnNewWindow();

	virtual void HandleDestroy();

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXExcelChildFrame)
	public:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	protected:
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CGXExcelChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CGXExcelChildFrame)
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	int m_nPrimary;
};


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

#endif //_GX_EX_FRM_H__

/////////////////////////////////////////////////////////////////////////////
