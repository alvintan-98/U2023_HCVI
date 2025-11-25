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

// DlgFrame.h : header file
//

#ifndef __SECDLGFRAME_H_
#define __SECDLGFRAME_H_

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

/////////////////////////////////////////////////////////////////////////////
// SECADlgFrame frame

// SEC_SDIFRAMEWND maps to SECFrameWnd of _SEC_DOCKWINDOWS is defined (as set by
// the build wizard if docking windows support was checked off), or CFrameWnd
// if it is not defined.

//@doc SECAFloatDocTemplate 
//@class Frame window for use by SECAFloatDocTemplate to allow scriptable frame creation.
//@BASE public | SEC_SDIFRAMEWND
//@comm
// This frame implements a simple SDI top level frame to be utilized by ActiveScript
// scripts during dynamic form creation. SEC_SDIFRAMEWND is a macro that expands
// to SECFrameWnd if Stingray docking windows have been installed (selected via the
// BuildWizard) or CFrameWnd if not.
//@xref <c SECAFloatDocTemplate> <c SECAFormObj>
class SECADlgFrame : public SEC_SDIFRAMEWND
{
	DECLARE_DYNCREATE(SECADlgFrame)
protected:
	SECADlgFrame();           // protected constructor used by dynamic creation

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECADlgFrame)
	protected:
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	virtual void PostNcDestroy();
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~SECADlgFrame();

	// Generated message map functions
	//{{AFX_MSG(SECADlgFrame)
	afx_msg void OnAppExit();
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECDLGFRAME_H_

/////////////////////////////////////////////////////////////////////////////
