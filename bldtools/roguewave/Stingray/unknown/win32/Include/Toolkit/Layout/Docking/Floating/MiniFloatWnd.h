/////////////////////////////////////////////////////////////////////////////
// MiniFloatWnd.h : Declaration of SECLayoutMiniFloatWnd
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
// Description:  Declaration of SECLayoutMiniFloatWnd base
//

// SECLayoutMiniFloatWnd

#ifndef __SECLAYOUTMINIFLOATWND_H__
#define __SECLAYOUTMINIFLOATWND_H__

// Header Includes
#include "toolkit\layout\docking\DragDrop\DockListn.h"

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
// SECLayoutMiniFloatWnd

class SECLayoutMiniFloatWnd : public CMiniFrameWnd
{
	DECLARE_DYNCREATE(SECLayoutMiniFloatWnd)

public:
// Construction
	SECLayoutMiniFloatWnd();
	virtual ~SECLayoutMiniFloatWnd();

	virtual BOOL Create(CWnd* pParent,SECLayoutNode* pRootNode,LPCTSTR lpszTitle,
									BOOL bHideOnClose,BOOL bCloseEnabled);
	virtual BOOL DisplayAndAutoInit(const CRect& rcScreenDisplay,SECLNDockingMgr* pMgr=NULL);
	virtual void ClearListener();

// Operations

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECLayoutMiniFloatWnd)
	public:
	//}}AFX_VIRTUAL

protected:
	virtual SECDockingListener* CreateDockingListener() { return new SECDockingListener; }

// Implementation
public:
	SECLayoutNode* GetFloatRootNode() { return m_pRootLayoutNode; }

	//{{AFX_MSG(CMiniFrameWnd)
	afx_msg void OnDestroy();
	afx_msg void OnClose();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

protected:
	SECLayoutNode* m_pRootLayoutNode;
	SECDockingListener* m_pListener;
	BOOL m_bHideOnClose;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNFloatingHwndContainer

// This derived container class is used to create and administrate
// a floating frame window used for dock floating operations.

class SECLNFloatingHwndContainer : public SECLNHwndContainer {
public:
	SECLNFloatingHwndContainer(HWND hContainerWnd);	
	virtual ~SECLNFloatingHwndContainer();	

	// Overrides
	virtual BOOL NodeToClient(LPPOINT lpPoint);
	virtual BOOL NodeToClient(LPRECT lpRect);
	virtual BOOL ClientToNode(LPPOINT lpPoint);
	virtual BOOL ClientToNode(LPRECT lpRect);
	
	virtual BOOL QueryNonClientMargins(UINT& nLeft,UINT& nTop,
									UINT& nRight,UINT& nBottom);	
	virtual BOOL DisplayContainer(const CRect& rcScreenDisplay);

	virtual BOOL IsContainerVisible();

	// New methods
	void SetAutoInitDockMgr(SECLNDockingMgr* pMgr) { m_pAutoInitDockMgr=pMgr; }
	SECLNDockingMgr* GetAutoInitDockMgr() { return m_pAutoInitDockMgr; }
	virtual BOOL CreateFloatingFrameWnd(SECLayoutNode* pRootNode,CWnd* pOwnerWnd,
										LPCTSTR lpszTitle=NULL,
										BOOL bHideOnClose=TRUE,
										BOOL bCloseEnabled=TRUE);

	SECLayoutMiniFloatWnd* GetFloatingFrame(){return m_pWndFloating;}

protected:
	// Overridables
	virtual inline SECLayoutMiniFloatWnd* CreateMiniFloatWnd(); 

protected:
	// Implementation
	SECLayoutMiniFloatWnd* m_pWndFloating;
	UINT m_nNCMarginLeft,m_nNCMarginTop;
	SECLNDockingMgr* m_pAutoInitDockMgr;
	
	static CTypedPtrList<CPtrList,SECLayoutMiniFloatWnd*> m_listOldMiniFloatWnds;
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


#endif //__SECLAYOUTMINIFLOATWND_H__
