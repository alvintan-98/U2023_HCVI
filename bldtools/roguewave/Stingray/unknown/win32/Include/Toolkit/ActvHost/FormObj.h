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

#ifndef __SECSCRIPTHOSTDOC_H_
#define __SECSCRIPTHOSTDOC_H_

/////////////////////////////////////////////////////////////////////////////
// SECAFormObj : See FormObj.cpp for implementation.

#include <afxctl.h>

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

class SECScriptHostDoc;


//@doc SECAFormObj 
//@mfunc void | SECAFormObj | FireOnLoad | Fires the OnLoad form event for this form.
//@xref <c SECAFormObj>

//@doc SECAFormObj 
//@mfunc void | SECAFormObj | FireOnUnload | Fires the OnUnload form event for this form.
//@xref <c SECAFormObj>

//@doc SECAFormObj
//@mfunc void  | SECAFormObj | SetDocument | Set the document
//@parm SECScriptHostDoc*  | pDoc | A pointer to the document
//@xref <c SECScriptHostDoc>

//@doc SECAFormObj
//@mfunc SECScriptHostDoc*  | SECAFormObj | GetDocument | Get the document
//@xref <c SECScriptHostDoc>

//@doc SECAFormObj
//@mfunc BOOL | SECAFormObj | IsVisible | returns current visibility state of the form
//@xref <c SECScriptHostDoc>


//@doc SECAFormObj 
//@class Form object for Active Scripting. This class implements a scriptable form object to link your script to your app.
//@BASE public | COleControl
//@xref <c SECAAppObj>


class SECAFormObj : public COleControl
{
	DECLARE_DYNCREATE(SECAFormObj)

public:

	//@access Contruction/Initialization

	//@cmember
	/* Constructor, independent*/
	SECAFormObj();

	//@cmember
	/* Constructor, link to SECScriptHostDoc*/
	SECAFormObj(SECScriptHostDoc *pDoc);


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECAFormObj)
	public:
	virtual void OnDraw(CDC* pdc, const CRect& rcBounds, const CRect& rcInvalid);
	virtual void DoPropExchange(CPropExchange* pPX);
	virtual void OnResetState();
	//}}AFX_VIRTUAL

// Implementation
protected:
	~SECAFormObj();

	DECLARE_OLECREATE_EX(SECAFormObj)    // Class factory and guid
	DECLARE_OLETYPELIB(SECAFormObj)      // GetTypeInfo
	DECLARE_PROPPAGEIDS(SECAFormObj)     // Property page IDs
	DECLARE_OLECTLTYPE(SECAFormObj)		// Type name and misc status

// Message maps
	//{{AFX_MSG(SECAFormObj)
		// NOTE - ClassWizard will add and remove member functions here.
		//    DO NOT EDIT what you see in these blocks of generated code !
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

// Dispatch maps
	//{{AFX_DISPATCH(SECAFormObj)
	BOOL m_visible;
	afx_msg void OnVisibleChanged();
	afx_msg void Show();
	afx_msg void Hide();
	afx_msg void Close();
	afx_msg void Enable(BOOL fEnable);
	afx_msg void Minimize();
	afx_msg void Maximize();
	afx_msg void Restore();

	//@cmember
	/* Return a pointer to the SECAAppObj dispatch for frame creation/loading.*/
	afx_msg LPDISPATCH GetApp();

	afx_msg void ShowMenu();
	afx_msg void HideMenu();
	afx_msg void Caption(LPCTSTR strNewCaption);
	afx_msg void DoEvents();
	//}}AFX_DISPATCH
	DECLARE_DISPATCH_MAP()

public:
// Event maps
	//@access Operations

	//@cmember
	/* returns current visibility state of the form*/
	BOOL IsVisible() { return m_visible; }

	//@cmember
	/* Set the document*/
	void SetDocument(SECScriptHostDoc* pDoc){ m_pDoc = pDoc; }
	//@cmember
	/* Get the document*/
	SECScriptHostDoc* GetDocument(){ return m_pDoc; }

	//{{AFX_EVENT(SECAFormObj)

	//@cmember
	/* Fire the OnLoad form event*/
	void FireOnLoad()
		{FireEvent(eventidOnLoad,EVENT_PARAM(VTS_NONE));}

	//@cmember
	/* Fire the OnUnload form event*/
	void FireOnUnload()
		{FireEvent(eventidOnUnload,EVENT_PARAM(VTS_NONE));}
	//}}AFX_EVENT
	DECLARE_EVENT_MAP()

// Dispatch and event IDs
public:
	enum {
	//{{AFX_DISP_ID(SECAFormObj)
	dispidVisible = 1L,
	dispidShow = 2L,
	dispidHide = 3L,
	dispidClose = 4L,
	dispidEnable = 5L,
	dispidMinimize = 6L,
	dispidMaximize = 7L,
	dispidRestore = 8L,
	dispidGetApp = 9L,
	dispidShowMenu = 10L,
	dispidHideMenu = 11L,
	dispidCaption = 12L,
	dispidDoEvents = 13L,
	eventidOnLoad = 1L,
	eventidOnUnload = 2L,
	//}}AFX_DISP_ID
	};

	SECScriptHostDoc *m_pDoc;
};

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif		// __SECSCRIPTHOSTDOC_H_

