/////////////////////////////////////////////////////////////////////////////
// FloatNode.h : Declaration of SECDockFloatingNode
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
// Description:  Declaration of SECDockFloatingNode
//


#ifndef __SECDOCK_FLOATING_NODE_H__
#define __SECDOCK_FLOATING_NODE_H__

// Header Includes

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

#if ( _MFC_VER < 0x0421 )
// disable warning 4097 for VC4.x:
// SECLNBorder intentially used as a synonym of SECLNBorder_T<SECLayoutNode>
// SECFloatableGripperNode used as a synonym for SECFloatableDockingNode_T<class SECReparentableGripperEx>
#pragma warning(disable:4097)
#endif 

// Types

// Forward Declarations

// Core query logic used as a mixin
class SECQueryChildTargetInfo {
protected:
	virtual SECLayoutNode* GetChildTargetHeadNode(SECLayoutNode* pChildTarget);
	virtual int GetChildTargetChildCount(SECLayoutNode* pChildTarget);
	virtual void GetGrandChildrenList(SECLayoutNode* pChildTarget,
								SECLayoutNodePtrList& listGrandChildren);
};

/////////////////////////////////////////////////////////////////////////////
// SECDockFloatingNode

//
// ISECDockInitiator			SECLayoutNode		ISECDockableNode
//	|								|				|
//	SECDefDockNodeInitiatorBase	 SECLNBorder SECDefDockNodeBase
//						  |			|		 |       ISECHookDockSourceHitTester
//SECQueryChildTargetInfo |         |     ----        |
//						| |         |     ||-----------
//						 SECDockFloatingNode			
//

//
// Floating dockable window
//

class ISECFloatingNode {
public:
	virtual ~ISECFloatingNode() {}
	virtual BOOL IsFloatingNode()=0;
	virtual BOOL ShowFloatingNode(BOOL bShow)=0;
};

// Used as an initiator (docking a pre-existing floating window)
// or as a dockable node (floating an existing docked window).

class SECDockFloatingNode :	public SECDefDockNodeInitiatorBase,
							public SECDefDockNodeBase,
							public SECLNBorder,
							public SECQueryChildTargetInfo,
							public ISECFloatingNode,
							public ISECHookDockSourceHitTester
{
public:
	SECDockFloatingNode();
	virtual ~SECDockFloatingNode();	

	virtual BOOL CreateFloatingNode(SECLayoutNode* pNodeChildToFloat,
							 SECLNDockingMgr* pDockMgr,
							 ISECLNContainer* pCntrChildToFloat,
							 LPCTSTR lpszTitle);

	// ISECDockInitiator Overrides
	virtual SECLayoutNode* InitForDrag(SECLNDockingMgr* pDockMgr,BOOL bTrueDragStart,
							SECDockInProgressInfo& DockingInfo);
	virtual ISECDockableNode* GetDockableNode(ISECDockTarget* pHitTarget,
							const CPoint& ptScreen,SECLNDockingMgr* pDockMgr,
							SECLNMemMgr* pDragMemMgr);
	virtual void PostDockProcessing(ISECDockTarget* pHitTarget,
							const CPoint& ptScreen,SECLNDockingMgr* pDockMgr,
							SECLNMemMgr* pDragMemMgr);
	virtual BOOL DenyContainerAsTarget() { return TRUE; }
	virtual BOOL DockNode(SECLNDockingMgr* pDockMgr,SECDockInsertionConstraints* pCnstr=NULL);
	virtual BOOL ToggleFloat(SECLNDockingMgr* pDockMgr);

	// ISECDockableNode Overrides
	virtual BOOL PredictInsertRectSecondary(const CPoint& ptScreenTest,
							CRect& rectScreenInsert,
							SECLNDockingMgr* pDockMgr,
							const SECDockInProgressInfo& DockingInfo);
	virtual BOOL DockNodeSecondary(const CPoint& ptScreenDock,
							SECLNDockingMgr* pDockMgr,
							const SECDockInProgressInfo& DockingInfo);
	virtual void RegisterAndResetMemMgr(SECLNDockingMgr* pDockMgr,
							const SECLNMemMgr* pOldMemMgrDuringDrag);		

	// Implementation of ISECFloatingNode
	virtual BOOL IsFloatingNode() { return TRUE; }
	virtual BOOL ShowFloatingNode(BOOL bShow);	

	// ISECHookDockSourceHitTester implementation
	virtual DWORD DenyChildSourceHitTest(const CPoint& ptScreenTest,
							SECLayoutNode* pChildHit);

protected:
	// Overridables
	virtual SECLayoutNode* CreateChildTarget(ISECLNContainer* pContainerThis);
	
protected:
	virtual ISECDockableNode* GetChildNodeForDocking();
	virtual ISECLNContainer* LocateContainer(SECLNDockingMgr* pDockMgr);
	virtual BOOL LoadBorderMargins(UINT& nLeft,UINT& nTop,
							UINT& nRight,UINT& nBottom,
							SECLNDockingMgr* pDockMgr);
	virtual BOOL RefreshMRUFloatSize(SECLNDockingMgr* pDockMgr);

	ISECLNContainer* m_pCntrNotYetReg;	
	BOOL m_bMarginsCached,m_bSuccessfullyFloated,m_bDidCreate;
	SECLayoutNode* m_pChildTarget;	
	SECLayoutNode* m_pNodeChildTryingToFloat;
	SECLNDockingMgr* m_pDockMgrRegistered;
	SECLayoutDockFactory m_LDockFactory;
};			

// Simple extension of SECDynGridLineTarget with additional logic
// to deny child target hit-testing, if specified.

//@doc SECFloatDynGridLineTarget 
//@class Internal Class. Refer only to the exported static functions below.
class SECFloatDynGridLineTarget : public SECDynGridLineTarget {
public:
	//@cmember
	/* Enables floating "MultiDock" support. */
	static void EnableMultiDock(BOOL bEnable=TRUE);

	//@cmember
	/* Queries the current "MultiDock" enablement state */
	static BOOL GetMultiDockEnabled();

	// override of base ISECHookDockTargetHitTester implementation
	virtual DWORD DenyChildTargetHitTest(const CPoint& ptScreenTest,
										SECLayoutNode* pChildHit);

protected:
	static BOOL m_bMultiDockMode;
};

/////////////////////////////////////////////////////////////////////////////
// SECFloatableDockingNode_T

//
// ISECDockInitiator		     ISECDockableNode	    SECLayoutNode
//	|								|					|
//	SECDefDockNodeInitiatorBase	 SECDefDockNodeBase	 <BaseNode>
//						|			|	             |
//			         SECFloatableDockingNode_T<BaseNode>

//
// A node of this type can initiate a drag, be docked to a target,
// and will create a floating parent initiator on docking over
// a NULL target.

template <class BaseNode>
class SECFloatableDockingNode_T :  public SECDefDockNodeInitiatorBase,
								   public SECDefDockNodeBase,
								   public BaseNode
{
public:
	SECFloatableDockingNode_T() { m_pCachedFloatNode=NULL; }
	virtual ~SECFloatableDockingNode_T() {
		// Do not delete m_pCachedFloatNode! This memory will be deallocated elsewhere.
		m_pCachedFloatNode=NULL;
		}

	// Overrides to create a floating dockable node (if applicable)
	virtual SECLayoutNode* InitForDrag(SECLNDockingMgr* pDockMgr,BOOL bTrueDragStart,
							SECDockInProgressInfo& DockingInfo);		
	virtual ISECDockableNode* GetDockableNode(ISECDockTarget* pHitTarget,
							const CPoint& ptScreen,SECLNDockingMgr* pDockMgr,
							SECLNMemMgr* pDragMemMgr);
	virtual void CleanupStateAfterDrag();
	virtual BOOL FloatNode(SECLNDockingMgr* pDockMgr,LPCRECT lpRectScreen=NULL);
	virtual BOOL ToggleFloat(SECLNDockingMgr* pDockMgr) { return FloatNode(pDockMgr); }	// docked to floating
	
	// SECDefHideableNode override	
	virtual BOOL ShowNode(BOOL bShow,BOOL bResetRefCount=FALSE,BOOL bRecurse=TRUE);	

	virtual void UpdateFrameTitle(){UpdateFrameTitle( (SECLNDockingMgr*)NULL);};
	virtual void UpdateFrameTitle(SECLNDockingMgr* pD);

protected:
	// Overridables
	virtual SECDockFloatingNode* CreateFloatingDockableNode() { return new SECDockFloatingNode; }
	
protected:
	// Implementation
	SECDockFloatingNode* m_pCachedFloatNode;
};


/////////////////////////////////////////////////////////////////////////////
// SECFloatableGripperNode

// A gripper node that can be floated as a floating docknode.

typedef SECFloatableDockingNode_T<SECReparentableGripperEx> SECFloatableGripperNode;

/////////////////////////////////////////////////////////////////////////////
// SECFloatingTargetGripper

// Gripper logic specific to the embedded child dock-target in an
// existing floated docknode.

class SECFloatingTargetGripper : public SECFloatableGripperNode,
								 public SECQueryChildTargetInfo
{
public:
	// Overrides of ISECDockEventReceiver
	virtual BOOL OnNotifyDockingEventComplete(SECLayoutNode* pNodeDocked,
							SECLayoutNode* pParentBeforeDock,
							SECLayoutNode* pParentAfterDock,
							SECLayoutNode* pTargetLN,
							SECLNMemMgr* pGarbageCollector);				
};

/////////////////////////////////////////////////////////////////////////////

#if ( _MFC_VER < 0x0421 )
// reenable warning 4097 for VC4.x:
#pragma warning(default:4097)
#endif 

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SECDOCK_FLOATING_NODE_H__
