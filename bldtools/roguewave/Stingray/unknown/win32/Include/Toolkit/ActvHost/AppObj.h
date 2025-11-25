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

// AppObj.h : header file
//
#ifndef __SEC_APP_OBJ_H
#define __SEC_APP_OBJ_H

#include "toolkit\ActvHost\FloatingDocTemplate.h"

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
// SECAAppObj command target

//@doc SECAAppObj 
//@class Application object loadable from an ActiveScript script.
//@BASE public | CCmdTarget
//@xref <c SECAFormObj>
class SECAAppObj : public CCmdTarget
{
	DECLARE_DYNCREATE(SECAAppObj)

	SECAAppObj();           // protected constructor used by dynamic creation

// Attributes
public:

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAAppObj)
	public:
	virtual void OnFinalRelease();
	//}}AFX_VIRTUAL

// Implementation
	void NotifyFrameClosed(CFrameWnd *pFrame);
protected:
	virtual ~SECAAppObj();

	// Generated message map functions
	//{{AFX_MSG(SECAAppObj)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
	// Generated OLE dispatch map functions
	//{{AFX_DISPATCH(SECAAppObj)

	//@cmember
	/* Load a form */
	afx_msg short OpenForm(LPCTSTR strFormPathName, BOOL fUseExisting, BOOL fOpenInEditMode);

	//@cmember
	/* Create a new form*/
	afx_msg short NewForm();

	//@cmember
	/* Get the dispatch of an existing form matching a specific name.*/
	afx_msg LPDISPATCH FormByName(LPCTSTR strFormName);

	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()
	DECLARE_INTERFACE_MAP()

	// Scriptable window information
	SECAFloatDocTemplate* GetFloatingDocTemplate();

	//running window state...
	CTypedPtrArray<CObArray, CFrameWnd *> m_arrScriptFrames;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SEC_APP_OBJ_H


/////////////////////////////////////////////////////////////////////////////

