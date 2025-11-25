/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITCTRLOLEDROPTARGET_H__
#define __SECEDITCTRLOLEDROPTARGET_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditCtrlOleDropTarget.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// SECEditCtrlOleDropTarget window

/////////////////////////////
// AutoDuck tag block block for SECEditCtrlOleDropTarget 

// adinsert AutoDuck insertion point for SECEditCtrlOleDropTarget 

//@doc SECEditCtrlOleDropTarget 
//@class A SECEditCtrlOleDropTarget object provides the communication mechanism between an
// SECEditCtrl window and the OLE libraries. Creating an object of this class allows a 
// SECEditCtrl window to accept data through the OLE drag-and-drop mechanism.  The 
// COleDropTarget class only forwards drop messages to CView derived classes.  This class
// enables message forwarding to the controller.
// 
// To get a window to accept drop commands, you should first create an object of the 
// SECEditCtrlOleDropTarget class, and then call the Register function with a pointer to the 
// desired SECEditCtrl object as the only parameter.
// 
// This class overrides a number of methods of the COleDropTarget class to call the appropriate
// SECEditCtrl methods.  
//@base public | COleDropTarget
//@xref <c SECEditCtrl>
class SECEditCtrlOleDropTarget : public COleDropTarget
{
	
public:
//@access Construction
	
	//@cmember
	/* Constructor. */
	SECEditCtrlOleDropTarget();

// Attributes
public:

// Operations
public:
//@access Overridable methods
	
	//@cmember
	/* Called when the cursor first enters the window. */
	virtual DROPEFFECT OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point);
	
	//@cmember
	/* Called when the cursor is dragged out of the window. */
	virtual void OnDragLeave(CWnd* pWnd);

	//@cmember
	/* Called repeatedly when the cursor is dragged over the window. */
	virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject,
		DWORD dwKeyState, CPoint point);
	
	//@cmember
	/* Called to determine whether the cursor is dragged into the scroll region of the window. */
	virtual DROPEFFECT OnDragScroll(CWnd* pWnd, DWORD dwKeyState,
		CPoint point);
	
	//@cmember
	/* Called when data is dropped into the window, default handler. */
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropEffect, CPoint point);
	
	//@cmember
	/* Called when data is dropped into the window, initial handler. */
	virtual DROPEFFECT OnDropEx(CWnd* pWnd, COleDataObject* pDataObject,
		DROPEFFECT dropDefault, DROPEFFECT dropList, CPoint point);

// Overrides

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditCtrlOleDropTarget)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~SECEditCtrlOleDropTarget();

	// Generated message map functions
protected:
	//{{AFX_MSG(SECEditCtrlOleDropTarget)
		// NOTE - the ClassWizard will add and remove member functions here.
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCTRLOLEDROPTARGET_H__
