/////////////////////////////////////////////////////////////////////////////
// LayListn.h : Declaration of SECLayoutWndListner
//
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
// Author:       Mark Isham
// Description:  Declaration of SECLayoutWndListener 
//
// $Header: $
// $NoKeywords: $

//
// SECLayoutWndListener base class
// A SECLayoutWndListener objects will listen for the appropriate window
// messages to automate the invocation of the proper layout recalcs.

#ifndef __SECLAYOUT_LISTENER_H__
#define __SECLAYOUT_LISTENER_H__

// Header Includes

#ifndef __SECLAYOUTNOD_H__
#include "toolkit\layout\layoutnd.h"
#endif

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

// Constants

// Macros

// Types

// Forward Declarations

/////////////////////////////////////////////////////////////////////////////
// SECLayoutWndListener

//@doc SECLayoutWndListener 
//@class Layout window message listener class
//@BASE public | SECWndListener
class SECLayoutWndListener : public stingray::foundation::SECWndListener
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLayoutWndListener();
	virtual ~SECLayoutWndListener();

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	//@cmember
	/* Configure the layout node to receive listener notifications*/
	virtual BOOL SetListenNode(SECLayoutNode* pLayoutNode);

	//@cmember
	/* Retrieve the layout node receiving listener notifications*/
	virtual SECLayoutNode* GetListenNode();
	
	// Accessor to discontinue OnSize Recalc/Realize processing
	virtual void EnableOnSizeRecalcProcessing(BOOL bEnable=TRUE) { m_bOnSizeRecalc=bEnable; }
	BOOL GetOnSizeRecalcProcessingEnablement() { return m_bOnSizeRecalc; }

	// Operations
	//@cmember
	/* Initializes a listener bridge between a window and layout node*/
	virtual BOOL AutoInit(SECLayoutNode* pRootNode,CWnd* pParent,BOOL bDialogProc=TRUE,BOOL bDoRecalc=TRUE,BOOL bInitUsingWindowRect=FALSE);

	//@cmember
	/* Initializes a listener bridge between a window and layout node*/
	virtual BOOL AutoInit(SECLayoutNode* pRootNode,CWnd* pParent,const CRect& rectNodeInitial,BOOL bDialogProc=TRUE,BOOL bDoRecalc=TRUE);

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECLayoutWndListener)
	//}}AFX_VIRTUAL

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	SECLayoutNode* m_pLayoutNode;
	BOOL m_bUseWindowRect;
	BOOL m_bOnSizeRecalc;

	// Implementation Member Functions

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	// Generated message map functions
protected:
	//{{AFX_MSG(SECLayoutWndListener)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg void OnGetMinMaxInfo(MINMAXINFO FAR* lpMMI);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnPaint();
	afx_msg void OnMeasureItem(int nIDCtl, LPMEASUREITEMSTRUCT lpMeasureItemStruct);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:

};

/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SECLAYOUT_LISTENER_H__

