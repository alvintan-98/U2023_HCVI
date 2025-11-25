/////////////////////////////////////////////////////////////////////////////
// Container.h : Declaration of ISECLNContainer and derived classes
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
// Description:  Declaration of ISECLNContainer and derived classes
//

#ifndef __SECLAYOUT_DOCKING_CONTAINER_H__
#define __SECLAYOUT_DOCKING_CONTAINER_H__

// Header Includes
#include "toolkit\Layout\LayoutNd.h"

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

// Forward declarations
class SECLNFloatingHwndContainer;
class SECLayoutMiniFloatWnd;

/////////////////////////////////////////////////////////////////////////////
// ISECLNContainer

// Abstraction of physical coordinate mapping performed via the owner
// windows of root level layout nodes. This abstraction allows the same
// logic to be used with containers other than HWND's.
// For use by SECLNDockingMgr

class ISECLNContainer {
public:
	virtual ~ISECLNContainer() {}

	// Coordinate mapping within the context of this container
	virtual BOOL ClientToScreen(LPPOINT lpPoint)=0;
	virtual BOOL ClientToScreen(LPRECT lpRect)=0;

	virtual BOOL ScreenToClient(LPPOINT lpPoint)=0;
	virtual BOOL ScreenToClient(LPRECT lpRect)=0;

	virtual BOOL NodeToClient(LPPOINT lpPoint)=0;
	virtual BOOL NodeToClient(LPRECT lpRect)=0;

	virtual BOOL ClientToNode(LPPOINT lpPoint)=0;
	virtual BOOL ClientToNode(LPRECT lpRect)=0;

	virtual BOOL NodeToScreen(LPPOINT lpPoint)=0;
	virtual BOOL NodeToScreen(LPRECT lpRect)=0;

	virtual BOOL ScreenToNode(LPPOINT lpPoint)=0;
	virtual BOOL ScreenToNode(LPRECT lpRect)=0;

	virtual CPoint GetNonClientOffset()=0;

	// Painting
	virtual void Invalidate(BOOL bErase)=0;
	virtual BOOL LockDesktopWindowUpdate(BOOL bLock=TRUE)=0;
	
	// Visibility
	virtual BOOL ShowWindow(BOOL bShow)=0;
	
	// Container positional negotiation, movement
	virtual BOOL GetClientRect(LPRECT lpRect)=0;
	virtual BOOL GetWindowRect(LPRECT lpRect)=0;
	virtual BOOL QueryNonClientMargins(UINT& nLeft,UINT& nTop,
									UINT& nRight,UINT& nBottom)=0;
	virtual BOOL DisplayContainer(const CRect& rcScreenDisplay)=0;
	virtual void RecalcLayout(BOOL bNotify=TRUE)=0;

	// Factory creational methods for context cloning.
	virtual ISECLNContainer* CreateCompatibleCntr()=0;
	virtual ISECLNContainer* CreateCompatibleFloatingCntr(
										SECLayoutNode* pRootNode,
										LPCTSTR lpszTitle,
										BOOL bHideOnClose=TRUE,
										BOOL bCloseEnabled=TRUE)=0;
	// container visibility
	virtual BOOL IsContainerVisible()
	{return TRUE;};
};

/////////////////////////////////////////////////////////////////////////////
// SECLNHwndContainer

// Implementation of ISECLNContainer specific for HWND's

class SECLNHwndContainer : public ISECLNContainer {
public:
	// Construction/Destruction
	SECLNHwndContainer(CWnd* pContainerWnd);
	SECLNHwndContainer(HWND hContainerWnd);

	// Implementation of ISECLNContainer
	virtual BOOL ClientToScreen(LPPOINT lpPoint);
	virtual BOOL ClientToScreen(LPRECT lpRect);
	virtual BOOL ScreenToClient(LPPOINT lpPoint);
	virtual BOOL ScreenToClient(LPRECT lpRect);

	// Node-Client conversions. Only applicable for containers with nonclient areas.
	virtual BOOL NodeToClient(LPPOINT)  { return TRUE; }
	virtual BOOL NodeToClient(LPRECT)	{ return TRUE; }
	virtual BOOL ClientToNode(LPPOINT)	{ return TRUE; }
	virtual BOOL ClientToNode(LPRECT)	{ return TRUE; }
	virtual BOOL NodeToScreen(LPPOINT lpPoint);
	virtual BOOL NodeToScreen(LPRECT lpRect);
	virtual BOOL ScreenToNode(LPPOINT lpPoint);
	virtual BOOL ScreenToNode(LPRECT lpRect);
	virtual CPoint GetNonClientOffset();

	// Painting
	virtual void Invalidate(BOOL bErase);
	virtual BOOL LockDesktopWindowUpdate(BOOL bLock=TRUE);

	// Visibility	
	virtual BOOL ShowWindow(BOOL bShow);	

	virtual BOOL GetClientRect(LPRECT lpRect);
	virtual BOOL GetWindowRect(LPRECT lpRect);
	virtual BOOL QueryNonClientMargins(UINT& nLeft,UINT& nTop,
									UINT& nRight,UINT& nBottom);
	virtual BOOL DisplayContainer(const CRect&) { return FALSE; } // N/A
	virtual void RecalcLayout(BOOL bNotify=TRUE);

	virtual ISECLNContainer* CreateCompatibleCntr() 
						{ return new SECLNHwndContainer(m_hWndContainer); }
	virtual ISECLNContainer* CreateCompatibleFloatingCntr(
										SECLayoutNode* pRootNode,
										LPCTSTR lpszTitle,
										BOOL bHideOnClose=TRUE,
										BOOL bCloseEnabled=TRUE);
						
	// Derived Public interface	
	virtual BOOL ReparentHwnd(HWND hWndChild);
	HWND GetContainerHWND() 			{ return m_hWndContainer; }
	void SetContainerHWND(HWND hWnd) 	{ m_hWndContainer=hWnd; }
	
	static void LockRecalcUpdate(BOOL bLock);
	static void RecalcLayoutAllFrames(BOOL bNotify=TRUE);
	static BOOL LockHWNDDesktopUpdate(BOOL bLock=TRUE);
	
protected:
	// Overridables
	
#ifdef OT_BLD_ADVDOCKWIN
	// Override to instantiate derived type
	virtual inline SECLNFloatingHwndContainer* CreateLNFloatingHWNDContainer(HWND hWndContainer);
#endif

protected:
	// Implementation
	HWND m_hWndContainer;
	
	static BOOL m_bLockRecalcUpdate;
};

/////////////////////////////////////////////////////////////////////////////
// ISECReparentableLayoutNode

// Mixin interface for layout node's that can support a reparenting action.

class ISECReparentableNode {
public:
	virtual ~ISECReparentableNode() {}

	// Reassign window ownership based on the context passed in via
	// the opaque ISECLNContainer pointer.
	virtual BOOL ReparentNode(ISECLNContainer* pNewOwner)=0;
	virtual ISECLNContainer* GetContainer()=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECDefReparentableNode

// Default implementation of the ISECReparentableNode interface.

class SECDefReparentableNode : public ISECReparentableNode {
public:
	SECDefReparentableNode() { m_pCurrentContainer=NULL; }
	
	// Implementation of ISECReparentableNode
	virtual BOOL ReparentNode(ISECLNContainer* pNewOwner);
	virtual ISECLNContainer* GetContainer() { return m_pCurrentContainer; }	
	
	// New Operations
	static void ClearReparentLink(SECLayoutNode* pRoot,ISECLNContainer* pCntr);

protected:
	// New Overridables
	virtual void SetNewNodeOwnerHWND(HWND) {}
	
protected:
	// Implementation
	virtual void ResetMemoryManagement();
	virtual BOOL ResetWindowLink(ISECLNContainer* pNewOwner);

	ISECLNContainer* m_pCurrentContainer;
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


#endif //__SECLAYOUT_DOCKING_CONTAINER_H__
