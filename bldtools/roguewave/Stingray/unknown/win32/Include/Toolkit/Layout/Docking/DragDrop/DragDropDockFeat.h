/////////////////////////////////////////////////////////////////////////////
// DragDropDockFeat.h : Declaration of SECDragDropDockingFeature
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
// Description:  Declaration of SECDragDropDockingFeature 
//

#ifndef __SEC_DRAG_DROP_DOCKING_FEATURE_H__
#define __SEC_DRAG_DROP_DOCKING_FEATURE_H__

#ifdef WIN32

// Header Includes
#include "toolkit\DragDrop\DragBase.h"
#include "toolkit\Layout\Docking\DockIFace.h"
#include "toolkit\Layout\Docking\DockMgr.h"
#include "toolkit\Layout\Docking\DockInfo.h"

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
class SECLNDockingMgr;
class ISECDockInitiator;
class ISECDockableNode;
class ISECDockTarget;
class SECDockInProgressInfo;

/////////////////////////////////////////////////////////////////////////////
// SECDragDropDockingFeature

//
// ISECDragDropFeature
//		|
//		SECDragDropDockingFeature
//

//
// SECDragDropDockingFeature class
// This is an implementation of ISECDragDropFeature specific to
// OT Advanced docking windows, and to be plugged into any
// SECDragDropTaskBase derived object (via the "bridge" pattern).

//@doc SECDragDropDockingFeature 
//@class Internal Class. Refer only to the exported static functions below.
class SECDragDropDockingFeature : public ISECDragDropFeature
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECDragDropDockingFeature();
	virtual ~SECDragDropDockingFeature();

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Set the docking manager associated with this feature. Use
	// the static members for the simplistic singleton model (common
	// case), or use the internal members if you want to use multiple
	// docking managers (less common).
	static void SetDefDockingMgr(SECLNDockingMgr* pMgr);
	static SECLNDockingMgr* GetDefDockingMgr();
	void SetDockingMgr(SECLNDockingMgr* pMgr);
	SECLNDockingMgr* GetDockingMgr();

	// Drag initiator - there can only be 1 active initiator
	// at any point in time (can only drag 1 root node at a time).
	static ISECDockInitiator* m_pDockInitiator;
	static ISECDockInitiator* GetActiveDockInitiator();
	static void SetActiveDockInitiator(ISECDockInitiator* pInitiator);

	// Realtime Drag Mode - allows "smooth" docking without prediction rects.

	//@cmember
	/* Enables realtime "Office-Style" docking support for the application. */
	static void SetRealtimeDrag(BOOL bEnable);

	//@cmember
	/* Queries the current enablement of realtime "Office-Style" docking support. */
	static BOOL GetRealtimeDrag();

	static SECLayoutNode* GetOrigInitiator();

	// Operations

	// Overrides

	// Implementation of ISECDragDropFeature
	virtual BOOL TestDragStartPoint(UINT nKeyFlags,const CPoint& ptScreenDragTest) ;
	virtual BOOL InitiateDrag(UINT nKeyFlags,const CPoint& ptScreenDragStart);
	virtual BOOL TrackDrag(UINT nKeyFlags,const CPoint& ptScreenMove);
	virtual BOOL EndDrag(UINT nKeyFlags,const CPoint& ptScreenDragEnd,BOOL bDoDrop);
	virtual BOOL DragDropToggleEvent(UINT nKeyFlags,const CPoint& ptScreenEvent);

	// Overridables
protected:
	virtual BOOL OnInitiateDrag(UINT nKeyFlags,const CPoint& ptScreenDragStart,BOOL bTrueStartOfDrag);
	virtual BOOL OnTrackDrag(UINT nKeyFlags,const CPoint& ptScreenMove,BOOL bTrueTrackDrag);
	virtual BOOL OnEndDrag(UINT nKeyFlags,const CPoint& ptScreenDragEnd,BOOL bDoDrop,BOOL bTrueEndOfDrag);

protected:
	//
	// Implementation Member Variables
	//
	SECLNDockingMgr* m_pDockingMgr;				// per-instance docking mgr
	static SECLNDockingMgr* m_pDefDockingMgr;	// app-wide default docking mgr
	HDC m_hScreenDC;
	SECLNMemMgr* m_pTempDragMemMgr;
	ISECDockableNode* m_pOldDockableNode;
	SECLayoutNode* m_pParentBeforeDrag;
	SECDockInProgressInfo* m_pDockingInfo;
	static BOOL m_bRealtimeDrag;
	BOOL m_bTrackInProgress;
	static SECLayoutNode* m_pOrigInitiator;
	CPoint m_ptScreenLastTrack;

	ISECDockInitiator* m_pOldInitiator;

	// RealizeNode lockdown optimizations
	SECLayoutNode* m_pOldLockdownNode,*m_pOldLockdownRoot;
	ISECLNContainer* m_pOldLockdownCntr;
	CRect m_rectOldLockdownNode;

	//
	// Implementation Member Functions
	//
	virtual HDC DoInitDC();
	virtual void DoReleaseDC(HDC hDC);
	virtual ISECDockInitiator* GetDockingInitiator(SECLNDockingMgr* pDockingMgr,
												const CPoint& ptScreenDragStart,
												BOOL bTrueStartOfDrag);
	virtual BOOL DoDrop(const CPoint& ptScreenDrop,ISECDockableNode* pDockNode,
						ISECDockTarget* pTargetHit,SECLNDockingMgr* pDockingMgr);
	virtual ISECDockTarget* GetTargetHit(const CPoint& ptScreenHit,
						SECLNDockingMgr* pMgr,
						ISECLNContainer* pDenyTargetCntr=NULL);
	virtual BOOL OnAdjustHitTargetForKeys(const CPoint& ptScreenTest,
						UINT nKeyFlags,ISECDockTarget** pTargetHit);
	virtual ISECDockableNode* QueryForDockableNode(const CPoint& ptHit,
						ISECDockTarget* pTarget,SECLNDockingMgr* pMgr);
	virtual void SetLockdownMode(SECLayoutNode* pNode,BOOL bLockDown,
						SECLNDockingMgr* pMgr,BOOL bEndOfDrag=FALSE,
						BOOL bForceSet=FALSE);

#ifdef SECDOCK_EXTENDED_DIAGNOSTICS
public:
	// Internal diagnostic tools
	void DumpDockTrackInfo(const CPoint& ptScreenMove,const CRect& rcScreenPredict,
									ISECDockTarget* pDockTargetForDrag);
#endif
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

#endif  //__SEC_DRAG_DROP_DOCKING_FEATURE_H__
