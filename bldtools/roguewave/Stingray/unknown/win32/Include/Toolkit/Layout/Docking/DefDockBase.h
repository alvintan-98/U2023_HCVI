/////////////////////////////////////////////////////////////////////////////
// DefDockSrc.h : Declaration of default dock node base classes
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
// Description:  Declaration of default dock node base classes
//

#ifndef __SECDEF_DOCKNODE_BASE__H__
#define __SECDEF_DOCKNODE_BASE__H__

#include "toolkit\Layout\BorderGraphic.h"
#include "toolkit\Layout\UndoNode.h"
#include "toolkit\Layout\Docking\DockIFace.h"
#include "toolkit\Layout\Docking\DockHT.h"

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
class SECDynGridLineTarget;

/////////////////////////////////////////////////////////////////////////////
// SECDefDockNodeInitiatorBase

//
// ISECDockInitiator
//		|
//		SECDefDockNodeInitiatorBase
//

// Mixin base class the provides a node with a default 
// docking initiator implementation.

class SECDefDockNodeInitiatorBase : public ISECDockInitiator {
public:
	SECDefDockNodeInitiatorBase();
	virtual ~SECDefDockNodeInitiatorBase();

	// Get/Set the "this" pointer to the layout node associated
	// with this object in a derived class.
	void SetThisNode(SECLayoutNode* pThisNode) { m_pThisNode=pThisNode; }
	SECLayoutNode* GetThisNode() { return m_pThisNode; }

	// Implementation of ISECDockInitiator. 
	// See ISECDockableNode prototype for a description of these methods.
	virtual SECLayoutNode* InitForDrag(SECLNDockingMgr* pDockMgr,BOOL bTrueDragStart,
							SECDockInProgressInfo& DockingInfo);	
	virtual ISECDockableNode* GetDockableNode(ISECDockTarget* pHitTarget,
							const CPoint& ptScreen,SECLNDockingMgr* pDockMgr,
							SECLNMemMgr* pDragMemMgr);
	virtual void PostDockProcessing(ISECDockTarget* pHitTarget,
							const CPoint& ptScreen,SECLNDockingMgr* pDockMgr,
							SECLNMemMgr* pDragMemMgr);
	virtual void RefreshDrawingPostDock(ISECDockableNode* pNodeDocked,
							SECLNDockingMgr* pDockMgr);
	virtual void RestoreStateAbortedDrag();
	virtual void CleanupStateAfterDrag();
	virtual BOOL DenyContainerAsTarget() { return FALSE; }
	virtual BOOL FloatNode(SECLNDockingMgr* /* pDockMgr */,
							LPCRECT lpRectScreen=NULL) { lpRectScreen; return FALSE; } // default no floatable
	virtual BOOL DockNode(SECLNDockingMgr* pDockMgr,SECDockInsertionConstraints* pCnstr=NULL);
	virtual BOOL ToggleFloat(SECLNDockingMgr* /* pDockMgr */) { return FALSE; }	// ditto

protected:
	// Implementation Member Funcsions
	virtual ISECDockTarget* LocateBorderTarget(SECLNDockingMgr* pDockMgr,
							SECDockingNodeConstraints* pDockCnstr,
							const SECDockInsertionConstraints& InsertConstraints);
	virtual ISECDockInitiator* LocateFloatInitiator();

	// Implementation Member Variables
	SECLayoutNode* m_pThisNode,*m_pRootBeforeDrag;
	POSITION m_posOrigInsertAfter;
	ISECLNContainer* m_pCntrBeforeDrag;
	SECLNMemMgr* m_pDragGarbageCollector;
	ISECDragEventGarbageCollector* m_pDragCollectorNode;
	ISECUndoableNode* m_pUndoableParentNode;
};

/////////////////////////////////////////////////////////////////////////////
// SECDefDockNodeBase

//
// ISECDockableNode		ISECHideableNode
//		|				|
//		|			SECDefHideableNode
//		|			|
//		SECDefDockNodeBase
//

// Mixin base class the provides a node with a default 
// docking node implementation.

//@doc SECDefDockNodeBase 
//@class Internal Class. Refer only to the exported static functions below.
class SECDefDockNodeBase : public ISECDockableNode,
						   public SECDefHideableNode
{
public:
	SECDefDockNodeBase();
	virtual ~SECDefDockNodeBase();

	// Get/Set the "this" pointer to the layout node associated
	// with this object in a derived class.
	void SetThisNode(SECLayoutNode* pThisNode) { m_pThisNode=pThisNode; }
	SECLayoutNode* GetThisNode() { return m_pThisNode; }

	//@cmember
	/* Enable the "thin border" drag prediction, similar to the VC++ IDE behavior */
	static void EnableThinDragBorder(BOOL bEnable=TRUE);

	//@cmember
	/* Get the current "thin border" drag prediction setting */
	static BOOL GetThinDragBorderMode();

	// Implementation of ISECDockableNode. 
	// See ISECDockableNode prototype for a description of these methods.
	virtual BOOL PredictInsertRectSecondary(const CPoint& ptScreenTest,
						CRect& rectScreenInsert,
						SECLNDockingMgr* pDockMgr,
						const SECDockInProgressInfo& DockingInfo);
	virtual void DrawInsertPrediction(HDC hScreenDC,const CRect& rectScreenInsert,
								ISECDockTarget* pHitTarget);
	virtual void ClearInsertPrediction(HDC hScreenDC);
	virtual BOOL DockNodeSecondary(const CPoint& ptScreenDock,
						SECLNDockingMgr* pDockMgr,
						const SECDockInProgressInfo& DockingInfo);
	virtual void RegisterAndResetMemMgr(SECLNDockingMgr* pDockMgr,
								const SECLNMemMgr* pOldMemMgrDuringDrag);									
	virtual ISECDockInitiator* LocateDockInitiatorParent();

protected:	
	// SECDefHideableNode override
	virtual BOOL OnShowNode(BOOL bShow);	

protected:

	// Implementation Member Functions
	virtual CBrush* CalcDrawDragRectParms(BOOL bFloating,CSize& szTracker,
								CRect& rcScreenTracker,CBrush** ppBrushLast);
	virtual CBrush* GetTrackerBrush(BOOL bThinBrush);

	CRect m_rcLastTracker;
	CSize m_szLastTracker;
	BOOL m_bLastTrackThinBrush;
	SECLayoutNode* m_pThisNode;
	ISECUndoableNode* m_pUndoableParentNode;	

	static CSize m_szTrackerOverTarget;
	static CSize m_szTrackerFloating;
	static BOOL m_bThinDragBorder;
};

/////////////////////////////////////////////////////////////////////////////
// SECDefDockTargetBase

// Common default implementation of some core dock-target functionality.
// This class can not be instantiated directly, but rather serves
// as a base class for concrete implementations.

class SECDefDockTargetBase : public ISECDockTarget,
							 public ISECHookDockTargetHitTester {
public:							 
	// Implementation of ISECDockTarget
	virtual BOOL PredictInsertRectPrimary(const CPoint& ptScreenTest,
									CRect& rectScreenInsert,
									SECLNDockingMgr* pDockMgr,
									const SECDockInProgressInfo& DockingInfo);
	virtual BOOL DockNode(ISECDockableNode* pNodeToDock,
									const CPoint& ptScreenDock,
									SECLNDockingMgr* pDockMgr,
									const SECDockInProgressInfo& DockingInfo);		

	// Implementation of ISECHookDockTargetHitTester
	virtual DWORD DenyChildTargetHitTest(const CPoint& ptScreenTest,
									SECLayoutNode* pChildHit);							 

protected:
	virtual SECLayoutNode* CreateDummyPredictInsertRectNode() { return new SECLayoutNode; }
	virtual BOOL InsertDockingNode(SECLayoutNode* pNodeInsert,
									const CPoint& ptNodeInsert,
									const CPoint& ptScreenInsert,
									BOOL bTrueDock,
									SECLNDockingMgr* pDockMgr,
									const SECDockInProgressInfo& DockingInfo);
	virtual BOOL RestoreStateFromBeforePrediction(SECLayoutNode* pNode);
};							 

/////////////////////////////////////////////////////////////////////////////
// SECReparentableLayoutNodeDC_T

template <class NodeDCBase>
class SECReparentableLayoutNodeDC_T : public NodeDCBase,
									  public SECDefReparentableNode {
public:
	// Override of SECDefReparentableNode
	virtual void SetNewNodeOwnerHWND(HWND hWndNew)	{ SetNodeOwnerHWND(hWndNew); }
};

//@doc SECReparentableNodeDC
//@type SECReparentableNodeDC | Class type that supports dockable DC based layout nodes
//@xref <c SECLayoutNodeDCBase>
typedef SECReparentableLayoutNodeDC_T<SECLayoutNodeDC> SECReparentableNodeDC;

/////////////////////////////////////////////////////////////////////////////
// SECReparentableGripperEx

class SECReparentableGripperEx : public SECReparentableLayoutNodeDC_T<SECLayoutNodeGripperEx>,
								 public ISECDockEventReceiver
{
public:
	// Implementation of ISECDockEventReceiver
	virtual BOOL OnNotifyDockingEventComplete(SECLayoutNode* pNodeDocked,
							SECLayoutNode* pParentBeforeDock,
							SECLayoutNode* pParentAfterDock,
							SECLayoutNode* pTargetLN,
							SECLNMemMgr* pGarbageCollector);
};

/////////////////////////////////////////////////////////////////////////////
// SECDefDragEventGarbageCollector

// Utility garbage collector used during the drag/drop operation.

class SECDefDragEventGarbageCollector : public ISECDragEventGarbageCollector {
public:
	SECDefDragEventGarbageCollector() { m_pGarbageCollector=NULL; }
	virtual ~SECDefDragEventGarbageCollector() {}
	
	virtual void SetDragGarbageCollector(SECLNMemMgr* pGarbageCollector) 
						{ m_pGarbageCollector=pGarbageCollector; }
	virtual SECLNMemMgr* GetDragGarbageCollector() { return m_pGarbageCollector; }
protected:
	SECLNMemMgr* m_pGarbageCollector;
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


#endif //__SECDEF_DOCKNODE_BASE__H__
