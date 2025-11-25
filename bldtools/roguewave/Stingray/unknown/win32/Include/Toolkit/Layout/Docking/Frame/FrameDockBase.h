/////////////////////////////////////////////////////////////////////////////
// FrameDockBase.h : Declaration of SECFrameDockingFeatureBase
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
// Description:  Declaration of SECFrameDockingFeatureBase 
//
// $Header: $
// $NoKeywords: $

#ifndef __SEC_FRAME_DOCKING_FEATURE_BASE_H__
#define __SEC_FRAME_DOCKING_FEATURE_BASE_H__

#ifdef WIN32

// Header Includes
#include "toolkit\layout\BorderClient.h"
#include "toolkit\layout\docking\DockIFace.h"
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

// Dock Site constants for EnableDocking.
// (Not coincedently, these match the CBRS_ALIGN_* values)
#define SEC_DOCK_LEFT  			0x1000L
#define SEC_DOCK_TOP 			0x2000L
#define SEC_DOCK_RIGHT 			0x4000L
#define SEC_DOCK_BOTTOM			0x8000L
#define SEC_DOCK_HORZ			(SEC_DOCK_TOP|SEC_DOCK_BOTTOM)
#define SEC_DOCK_VERT			(SEC_DOCK_LEFT|SEC_DOCK_RIGHT)
#define SEC_DOCK_ANY			(SEC_DOCK_HORZ|SEC_DOCK_VERT)

// Border Client layout constants for SetBorderLayout
#define SEC_DOCKBORDERS_TBLR	SECLNBorderClient::TopBottomLeftRight
#define SEC_DOCKBORDERS_LRTB	SECLNBorderClient::LeftRightTopBottom

// Macros

// Types

// Forward Declarations
class SECVirtualDockbar;
class SECLNSizableDockBorder;
class SECLNDockBorderClientEdge;

/////////////////////////////////////////////////////////////////////////////
// SECClientWndNode

// Client window node supports the default implementation of ISECUndoableNode
class SECClientWndNode : public SECLayoutNode, public SECDefUndoableNode {};

/////////////////////////////////////////////////////////////////////////////
// SECFrameDockingFeatureBase

//@doc SECFrameDockingFeatureBase 
//@class Advanced docking frame window feature base class
//@comm Provides base advanced docking functionality that is not tied directly
// to a particular docking target type. The frame docking feature is the primary
// interface utilized to merge advanced docking window support with a particular
// frame window. SECFrameDockingFeatureBase is not intended to be instantiated
// directly, but rather serve as a base class for a concrete implementation.
//@xref <c SECFrameDockingFeature>
class SECFrameDockingFeatureBase : public ISECLNBorderClientEventRcvr
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:
	// Initialization/Destruction
	SECFrameDockingFeatureBase();
	virtual ~SECFrameDockingFeatureBase();

	enum DockSite { top, bottom, left, right };

	//@access Operations

	//@cmember
	/* Enable docking to the specified borders */
	virtual BOOL EnableDocking(CWnd* pParent,DWORD dwDockStyle=SEC_DOCK_ANY,
							BOOL bCreateNewLocalDockMgr=FALSE,
							SECLNDockingMgr* pMgr=NULL);

	//@cmember
	/* Dock a dockable layout node to the associated frame window */
	virtual BOOL DockNode(SECLayoutNode* pNode) { return DockNode(pNode,top); }

	//@cmember
	/* Dock a dockable layout node to the associated frame window */
	virtual BOOL DockNode(SECLayoutNode* pNode,DockSite site);

	//@cmember
	/* Float a dockable layout node to the specified screen rectangle */
	virtual BOOL FloatNode(SECLayoutNode* pNode,LPCRECT lpRectScreen=NULL);	

	//@cmember
	/* Show/Hide an associated dockable layout node */
	virtual BOOL ShowNode(SECLayoutNode* pNode,BOOL bShowNode=TRUE);

	//@cmember
	/* Toggle the current visibility state of an associated dockable node */
	virtual BOOL ToggleNodeVisible(SECLayoutNode* pNode);	

	//@cmember
	/* Query the current visibility state of an associated dockable node */
	virtual BOOL GetNodeVisible(SECLayoutNode* pNode, BOOL bCheckContainer = TRUE); // Fix# 104

	//@access Configuration

	//@cmember
	/* Set the current border layout algorithm used for positioning the associated dockable nodes */
	virtual void SetBorderLayout(SECLNBorderClient::BorderAlgorithm BorderAlg,BOOL bRecalc=TRUE);

	//@cmember
	/* Set floating window parameters associated with a specific dockable node */
	virtual BOOL SetFloatConfig(SECLayoutNode* pNode,BOOL bHideOnClose,BOOL bCloseEnabled=TRUE,
								CRect* pMRUFloatRect=NULL);

	// Utility Functions
	static SECFrameDockingFeatureBase::DockSite DWordToDocksite(DWORD dwSite);
	static DWORD DocksiteToDWord(SECFrameDockingFeatureBase::DockSite site);
	static SECLNBorderClient::BorderPosition DocksiteToBorderPos(SECFrameDockingFeatureBase::DockSite site);
	SECLNDockingMgr* GetActiveDockMgr() { return m_pActiveDockMgr; }

protected:
	// Implementation of ISECLNBorderClientEventRcvr
	virtual void OnClientRectChanged(const CRect&);

	// Overridables

	// Notification the OnSizeParent event has occurred
	virtual LRESULT OnNotifyOnSizeParent(AFX_SIZEPARENTPARAMS* lpLayout);
	virtual LRESULT OnNotifyPostOnSizeParent() { return 1; }

	// Initialization of the docking border nodes.
	virtual BOOL InitializeDockingBorders(CWnd* pParent,DWORD dwDockStyle);

	// Initialization of the docking window listener
	virtual BOOL InitializeDockingWindowListner(CWnd* pParent,SECLayoutNode* pRootNode,
											SECLNDockingMgr* pMgr);

	// Must override this function to create the proper target type!											
	virtual SECLayoutNode* CreateDockingTarget(SECLayoutNode* pParent,
							DockSite site,CWnd* pParentWnd)=0;	// must override!											

	// Object Creation Overridables
	virtual inline SECVirtualDockbar* 		CreateVirtualDockbar();
	virtual inline SECLNBorderClientEdge* 	CreateBorderClientEdge()	{ return new SECLNBorderClientEdge; }
	virtual inline SECLNSizableDockBorder* 	CreateSizableDockBorder();
	virtual inline SECLNBorderClient* 		CreateBorderClientNode()	{ return new SECLNBorderClient; }
	virtual inline SECLayoutNode* 			CreateClientNode() 			{ return new SECClientWndNode; }
	virtual inline SECDockingListener* 		CreateDockingListener() 	{ return new SECDockingListener; }
	virtual inline SECLNDockingMgr* 		CreateDockingMgr(BOOL /* bDefMgr */) { return new SECLNDockingMgr; }

protected:
	// Implementation Member Functions
	virtual BOOL CreateClientWnd(CWnd* pParentWnd);
	virtual BOOL CreateClientEdges(CWnd* pParentWnd,DWORD dwDockStyle);
	virtual BOOL CreateSizableBorders(CWnd* pParentWnd);
	virtual void CreateDockingTargetBorders(CWnd* pParentWnd);
	virtual SECLNSizableDockBorder* GetBorderSizingNode(DockSite site);
	virtual SECLayoutNode* GetBorderTarget(DockSite site);
	virtual SECLNDockingMgr* GetAppropDockingMgr(BOOL bCreateNewLocalDockMgr,
								SECLNDockingMgr* pMgr);
	virtual DWORD ConvertDockSiteToBorderStyle(DockSite site,BOOL& bHorz);
	virtual BOOL ResetSizableBorderVirtualRects();
	virtual SECDockingNodeConstraints* CreateDockNodeCnstrIfNeeded(
								SECLayoutNode* pNode,SECLNDockingMgr* pMgr);

	// Implementation Member Variables
	
	// Implementation for hooking into the attached window
	SECVirtualDockbar* m_pVirtualDockBar;
	SECDockingListener* m_pDockingListener;
	
	// Docking mgr hooks
	SECLNDockingMgr* m_pLocalAllocDockMgr;
	SECLNDockingMgr* m_pActiveDockMgr;

	// Default docking mgr allocation ref-counting.
	static SECLNDockingMgr* m_pDefDockingMgr;
	static void RefCountDefDockMgrAlloc(BOOL bIncrease);
	static int m_nDefDockMgrRefCount;

	// Members of the border layout
	SECLNMemMgr m_NodeMemMgr;	// for simplified memory management	
	SECLNBorderClient* m_pBorderClientParent;	
	SECLNBorderClientEdge* m_pBorderTop,*m_pBorderBottom,*m_pBorderLeft,*m_pBorderRight;
	SECLNSizableDockBorder* m_pBorderTopSize,*m_pBorderBottomSize,*m_pBorderLeftSize,*m_pBorderRightSize;
	SECLayoutNode* m_pBorderTargetTop,*m_pBorderTargetBottom,*m_pBorderTargetLeft,*m_pBorderTargetRight;
	SECLayoutNode* m_pClientWndNode;
	
	// Floating ptr pointing to the attached root layout node. 
	// Most likely m_pBorderClientParent
	SECLayoutNode* m_pRootNode;
	
	friend class SECVirtualDockbar;
};

/////////////////////////////////////////////////////////////////////////////
// SECVirtualDockbar

// Since our layout logic is nicely encapsulated outside a traditional
// CDockBar, we do not need a heavyweight window to administrate our
// advanced docking windows. Instead, the frame docking feature
// will create 1 "virtual dockbar" window that in turn will propagate
// WM_SIZE_PARENT events to the docking feature, thus providing us
// a hook to customize the size of the client area.

#define WM_POST_SIZEPARENT	WM_USER + 0x11df

class SECVirtualDockbar : public CWnd
{
// Construction
public:
	SECVirtualDockbar();
	virtual ~SECVirtualDockbar();

	virtual BOOL Create(CWnd* pParentWnd,SECFrameDockingFeatureBase* pDockingFeature,UINT nID=0);

	// Invoke to reset the default window id. Note that the default id will
	// be incremented after each successful invocation to Create flagged
	// for a default id, thus creating unique windows.
	static void SetDefaultWindowID(UINT nID);
	static UINT GetDefaultWindowID();

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECVirtualDockbar)
	//}}AFX_VIRTUAL

	// Generated message map functions
protected:
	//{{AFX_MSG(CMyWnd)
	afx_msg LRESULT OnSizeParent(WPARAM wParam,LPARAM lParam);
	afx_msg LRESULT OnPostSizeParent(WPARAM wParam,LPARAM lParam);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

protected:
	// Implementation
	SECFrameDockingFeatureBase* m_pDockingFeature;

	static UINT m_nDefaultID;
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

#endif	// WIN32

#endif  //__SEC_FRAME_DOCKING_FEATURE_H__
