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

// gxchfrm.h : header file
//

#ifndef _GX_CH_FRM_H__
#define _GX_CH_FRM_H__

#include "grid\gxfradpt.h"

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

/////////////////////////////////////////////////////////////////////////////

class CGXTabCreateInfo;

class CGXWChildFrame : public CMDIChildWnd, public CGXMDIFrameAdapter
{
	DECLARE_DYNCREATE(CGXWChildFrame)
public:
	CGXWChildFrame();

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXWChildFrame)
	public:
	protected:
	virtual BOOL OnCreateClient(LPCREATESTRUCT lpcs, CCreateContext* pContext);
	virtual void PostNcDestroy( );
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CGXWChildFrame();
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

// Generated message map functions
protected:
	//{{AFX_MSG(CGXWChildFrame)
	//}}AFX_MSG
		
	afx_msg LRESULT OnInitNew( WPARAM, LPARAM );
	afx_msg LRESULT OnInitFromFile( WPARAM, LPARAM );
	afx_msg void InsertWorkSheet();
	afx_msg void DeleteWorkSheet();
	afx_msg void CanInsertWorkSheet(CCmdUI* pUI);
	afx_msg void CanDeleteWorkSheet(CCmdUI* pUI);
	afx_msg void OnWindowNew();
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//

#endif //_GX_CH_FRM_H__
