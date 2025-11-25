/////////////////////////////////////////////////////////////////////////////
// DynGrid2d.h : Declaration of SECLNDynamicGrid2d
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
// Description:  Declaration of SECLNDynamicGrid2d class
//

// 2 dimensional implementation of SECLNDynamicGridLine

#ifndef __SECLNDYNAMIC_GRID_2D_H__
#define __SECLNDYNAMIC_GRID_2D_H__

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

// Forward Declarations

// Types

/////////////////////////////////////////////////////////////////////////////
// ISECPreferredNodeRectSet

// Very simplistic interface for preferred rect reset toggle.

class ISECPreferredNodeRectSet {
public:
	virtual ~ISECPreferredNodeRectSet() {}
	virtual void FlagPreferredRectResetOnNextRecalc()=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNDynamicGrid2d

class SECLNDynamicGrid2d : 	public SECLNDynamicGridLine,
							public ISECPreferredNodeRectSet {

public:	
	SECLNDynamicGrid2d();
	virtual ~SECLNDynamicGrid2d() {}

	// SECLNDynamicGridLine overrides
	virtual void SetSplitterRealtimeDragMode(BOOL bEnable=TRUE);
	virtual void InitializeLine(HWND hWndParent,BOOL bHorzOrientation=TRUE);
	virtual int AddLayoutNode(SECLayoutNode* pNodeToAdd,
							SECDynGridInsertConstraints& InsertConstraint);
	virtual int RemoveLayoutNode(SECLayoutNode* pNodeToRemove);
	virtual int GetNodeCellChildCount();
	virtual SECLayoutNode* GetHeadCellNode();
	virtual SECLayoutNode* LocateCellNodeFromPoint(const CPoint& ptNodeHit,BOOL& bAfter,
													SECLNDynamicGridLine** ppLineParent);
	virtual void AppendChildNodeList(SECLayoutNodePtrList& listNodes);													
	virtual BOOL CalcChildConstraints(SECLayoutNode* pChild,SECDynGridInsertConstraints& cnstr);

	// ISECUndoableNode overrides
	virtual ISECUndoableNode* QueryOptimalUndoNode() { return this; }

	// ISECPreferredNodeRectSet implementation
	virtual void FlagPreferredRectResetOnNextRecalc() { m_bResetPreferredRectOnNextRecalc=TRUE; }

protected:
	// SECLayoutNode overrides
	virtual CRect OnRecalcLayout(const CRect& rectDesired,BOOL bChildNegotiate,
								 BOOL bStrictRecalc);

	// Overridables
	virtual SECLNDynamicGridLine* CreateDynGridLine() { return new SECLNDynamicGridLine; }
	virtual SECLNDynamicGridLine* CreateNewLineChildAndInsertNode(
								SECLayoutNode* pNodeToAdd,
								SECDynGridInsertConstraints& InsertConstraint);
	virtual void OnSetNewChildOrientation(SECLayoutNode* pNodeToAdd,
								SECDynGridInsertConstraints& InsertConstraint);

protected:
	
	// Implementation Member Functions
	virtual SECLNDynamicGridLine* LocateChildLine(SECLayoutNode* pSearchNode);
	virtual SECLNDynamicGridLine* GetHeadOrTailChildLine(BOOL bGetTail);

	// Implementation Member Variables
	BOOL m_bResetPreferredRectOnNextRecalc;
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


#endif //__SECLNDYNAMIC_GRID_2D_H__
