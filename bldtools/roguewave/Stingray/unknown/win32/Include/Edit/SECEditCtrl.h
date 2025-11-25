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

#ifndef __SECEDITCTRL_H__
#define __SECEDITCTRL_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


/////////////////////////////
// AutoDuck tag block block for SECEditCtrl 
//@doc SECEditCtrl
//@mdata BOOL  | SECEditCtrl | m_bAutoDelete | Indicates
// whether the associated model should be auto-deleted when
// this object goes out of scope, or when SetEdit is called.
//@xref <c SECEditCtrl> <mf SECEditCtrl::SetEdit>

// adinsert AutoDuck insertion point for SECEditCtrl 

//@doc SECEditCtrl
//@mdata SECEdit*  | SECEditCtrl | m_pSECEdit | 
// The data model associated with this window.
//@xref <c SECEditCtrl> <c SECEdit>

//@doc SECEditCtrl
//@mdata SECEditCtrlOleDropTarget  | SECEditCtrl | m_dt | 
// Custom drop target for SECEditCtrl. 
//@xref <c SECEditCtrl> <c SECEditCtrlOleDropTarget>

//@doc SECEditCtrl 
//@class The SECEditCtrl class combines a CWnd with a SECEditViewport
// for rendering the data associated with the model (SECEdit) and
// directing user input to the controller (SECEditController).
// This class represents the view portion of the model-view-controller
// triad.
//@xref <c SECEdit> <c SECEditController> c SECEditViewport>
//@base public | SECEditCtrlWrapper_T
//@base public | CWnd
//@base public | SECEditViewport
//@end
class SECEditCtrl : public SECEditCtrlWrapper_T<CWnd, SECEditViewport>
{
public:
	//@access Construction / initialization
	
	//@cmember
	/* Constructor. */
	SECEditCtrl();
	DECLARE_DYNAMIC(SECEditCtrl);

	//@cmember
	/* Initializes SECEditCtrl to a control in a dialog. */
	virtual BOOL Initialize(UINT nID, CWnd* pParentWnd, DWORD dwExStyle = WS_EX_CLIENTEDGE);

	//@cmember
	/* Returns a pointer to the data model. */
	virtual SECEdit* GetEdit();

	//@cmember
	/* Specifies a new default model. */
	virtual void SetEdit(SECEdit* pEdit, BOOL bAutoDelete = FALSE);

	virtual COleDropTarget* CreateDropTarget(BOOL& bAutoDelete);

	virtual ~SECEditCtrl();

// Attributes
public:


// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECEditCtrl)
	//}}AFX_VIRTUAL

//@access Implementation
protected:

	//@cmember
	/* Creates the data model used internally by SECEditCtrl */
	virtual void CreateNewEdit();

	// Generated message map functions
protected:

	//{{AFX_MSG(SECEditCtrl)
	afx_msg UINT OnGetDlgCode();
	afx_msg int OnMouseActivate(CWnd* pDesktopWnd, UINT nHitTest, UINT message);
	afx_msg void OnSetFocus(CWnd* pOldWnd);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

//@access Protected data members
protected:

	
	//@cmember
	/* The data model associated with this window. */
	SECEdit* m_pSECEdit;

	//@cmember
	/* Indicates whether to auto-delete the associated model. */
	BOOL m_bAutoDelete;
};


// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCTRL_H__
