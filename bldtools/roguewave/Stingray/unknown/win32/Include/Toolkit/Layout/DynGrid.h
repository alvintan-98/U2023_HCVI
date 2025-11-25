/////////////////////////////////////////////////////////////////////////////
// DynGrid.h : Declaration of SECLNDynamicGridLine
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
// Description:  Declaration of SECLNDynamicGridLine class
//

#ifndef __SECLNDYNAMIC_GRID_LINE_H__
#define __SECLNDYNAMIC_GRID_LINE_H__

// Header Includes
#include "toolkit\layout\NodeSplt.h"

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

//
// Class SECLNDynamicGridLine
//
// This layout node type is provided
// as a convenience for inserting several splitters side by side without
// the need to consider deep tree nesting. For example, scenarios like this
// are now easily possible:
//
// -----------------
// | A | B | C | D |
// -----------------
//
// Instead of having to manually track a complex tree like this:
// 
// -------------------------
// | ----------------- |   |
// | | --------- |   | |   |
// | | | A | B | | C | | D |
// | | --------- |   | |   |
// | ----------------- |   |
// -------------------------
//
// In addition, SECLNDynamicGridLine supports "virtual splitters",
// i.e. the capability for 1 splitter to be dragged beyond the contents
// of 1 of its panes. For example, the splitter between A,B above
// could conceivably be dragged to the right past node C (with the
// requisite change in layout administrated by the composite parent).
// 
// Static nodes (non-resizable via splitter) can also be inserted 
// anywhere in the line.
//

/////////////////////////////////////////////////////////////////////////////
// SECDynGridInsertConstraints

// Insertion constraints associated with a new node addition to 
// an SECLNDynamicGridLine derived class. Encapsulates
// several diverse insertion criteria in an easy to use object,
// rather than exposing via a long, convoluted API.

//@doc SECDynGridInsertConstraints 
//@class Insertion constraints associated with a new node addition to the grid.
//@xref <c SECDockInsertionConstraints>
class SECDynGridInsertConstraints {
public:
	SECDynGridInsertConstraints();
	virtual ~SECDynGridInsertConstraints();

	//@access Operations

	//@cmember
	/* Copy insertion constraints from a different insertion constraint object. */
	virtual void CopyFrom(const SECDynGridInsertConstraints& Src);

	//@cmember
	/* Reset constraints to acceptable defaults. */
	virtual void Reset();

	//@access Configuration

	//@cmember Insertion will occur relative to this node. If NULL, insertion will occur at head or tail.
	SECLayoutNode* m_pNodeRelative;

	//@cmember Used in conjunction with m_pNodeRelative, controls if insertion should be before or after. If m_pNodeRelative is NULL, TRUE denotes tail, FALSE head.
	BOOL m_bInsertAfter;

	//@cmember
	/* Alternate to m_pNodeRelative relative insertion specification */
	void SetInsertPosition(UINT nPos,BOOL bAfter=TRUE,BOOL bPrimaryCnstr=TRUE);

	//@cmember
	/* Get the insertion position configured by SetInsertPosition */
	BOOL GetInsertPosition(UINT& nPos) const;	
	
	//@cmember If TRUE, insertion will create a new line before or after the parent line of the set relative insertion node/position.
	BOOL m_bCreateNewLine;

	//@cmember If TRUE, node will be bounded by a sizing splitter if it has an adjacent neighbor. If FALSE, no sizing splitter will be provided.
	BOOL m_bDynamicNode;

	//@cmember Forced insertion size. If positive, node will be inserted with this size (width for horizontal, height for vertical). If negative (default) an average size will be used.
	int m_nForcedSize;			

	//@cmember Forced newline insertion size. Similar to m_nForcedSize, but applied only to new line creation (m_bCreateNewLine==TRUE, or first insertion)
	int m_nForcedNewLineSize;	

	void SetInsertPoint(const CPoint& ptNodeInsert,BOOL bEnable=TRUE);
	BOOL GetInsertPoint(CPoint& ptNodeInsert);

protected:
	BOOL m_bInsertPointActive;
	CPoint m_ptInsert;
	UINT m_nNodeRelativePos;
	BOOL m_bNumericPosPrimary;
	UINT m_nNodeRelativeLinePos;	// utility value for use with SetInsertPosition

	friend class SECLNDynamicGrid2d;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNDynamicGridLineCell

class SECLNDynamicGridLineCell {
public:
	SECLNDynamicGridLineCell();	

	BOOL m_bDynamicCell;
	SECLNVirtualSplitter* m_pSplitterPrev,*m_pSplitterNext;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNDynamicGridLine

//
//						ISECParentOfNegotiableChildNode
//								  |
//						SECParentOfNegotiableChildNode
//								  |	 ISECVirtualSplitterObserver
// SECLayoutNode ISECUndoableNode |	  		|		ISECReparentableNode
//			|			  |		  |	       	|			|
//			------------- |	      | --------|	    -----
//						| |	      ||	------------|
//						| |	      ||	|
//					SECLNDynamicGridLine

class SECLNDynamicGridLine : 	public SECLayoutNode,
								public ISECUndoableNode,
								public ISECVirtualSplitterObserver,
								public ISECReparentableNode,
								public SECParentOfNegotiableChildNode,
								public SECDefHideableNode
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLNDynamicGridLine();
	virtual ~SECLNDynamicGridLine();

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...
	enum SizingAlgorithm { 	SizeFirstToLast, 	// apply size changes to left/top cell first, then work outward
							SizeLastToFirst, 	// apply size changes to right/bottom cell first, then work inward
							SizeAllEqually };	// apply size changes equally to all elements in list

	void SetSizingAlgorithm(SizingAlgorithm Algorithm)  { m_SizingAlgorithm=Algorithm; }
	SizingAlgorithm GetSizingAlgorithm()				{ return m_SizingAlgorithm; }

	static void SetDefSizingAlgorithm(SizingAlgorithm Alg);
	static SizingAlgorithm GetDefSizingAlgorithm();

	// "Stretch to contain" mode will grow/shrink this 
	// node to accomodate new additions, removals.
	void SetStretchToContainChildrenMode(BOOL bEnable=TRUE);
	BOOL GetStretchToContainChildrenMode() 					{ return m_bStretchToContain; }

	virtual void SetSplitterRealtimeDragMode(BOOL bEnable=TRUE);
	BOOL GetSplitterRealtimeDragMode() { return m_bSplitterRealtimeDrag; }

	HWND GetParentWindow(){return m_hWndParent;};
	
	// Overrides
	// SECLayoutNode overrides

	// Operations
	virtual void InitializeLine(HWND hWndParent,BOOL bHorzOrientation=TRUE);

	virtual int AddLayoutNode(SECLayoutNode* pNodeToAdd);
	virtual int AddLayoutNode(SECLayoutNode* pNodeToAdd,
							SECDynGridInsertConstraints& InsertConstraint);
	virtual int RemoveLayoutNode(SECLayoutNode* pNodeToRemove);

	// ISECUndoableNode implementation	
	virtual ISECUndoableNode* QueryOptimalUndoNode();
	virtual int UndoableRemoveLayoutNode(SECLayoutNode* pNodeToRemove);
	virtual int RestoreLastRemoveLayoutNode();
	virtual int RestoreRemoveLayoutNode(SECLayoutNode* pNode);	
	
	// ISECReparentableNode implementation
	virtual BOOL ReparentNode(ISECLNContainer* pNewOwner);	
	virtual ISECLNContainer* GetContainer() { return NULL; }	

	// Utility Functions
	virtual SECLayoutNode* LocateCellNodeFromPoint(const CPoint& ptNodeHit,BOOL& bAfter,
													SECLNDynamicGridLine** ppLineParent);
	virtual BOOL HasChildNode(SECLayoutNode* pChild);
	virtual int GetNodeCellChildCount() { return (int)m_listOrderedNodeCells.GetCount(); }
	virtual SECLayoutNode* GetHeadCellNode() { return m_listOrderedNodeCells.GetHead(); }
	virtual SECLayoutNode* GetAdjacentCellNode(SECLayoutNode* pNodeRelative,BOOL bNextNode=TRUE);
	virtual SECLNDynamicGridLineCell* GetCell(SECLayoutNode* pNode);
	virtual UINT CalcAvgCellSize(BOOL bCalcForInsertion=FALSE);
	virtual void AppendChildNodeList(SECLayoutNodePtrList& listNodes);
	virtual BOOL CalcChildConstraints(SECLayoutNode* pChild,SECDynGridInsertConstraints& cnstr);

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	// SECLayoutNode overrides
	virtual CRect OnRecalcLayout(const CRect& rectDesired,BOOL bChildNegotiate,
								 BOOL bStrictRecalc);

	// ISECVirtualSplitterObserver overrides
	virtual void OnNotifySplitterMovement(SECLNVirtualSplitter* pSplitter,
										int nDeltaX,int nDeltaY);

	// New Overridables
	virtual void OnSetNewChildOrientation(SECLayoutNode* pNodeToAdd,
								SECDynGridInsertConstraints& InsertConstraint);

	// Object Allocation
	virtual SECLNVirtualSplitter* CreateVirtualSplitter();

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	SizingAlgorithm m_SizingAlgorithm;
	SECLayoutNodePtrList m_listOrderedNodeCells;
	CTypedPtrMap<CMapPtrToPtr,SECLayoutNode*,SECLNDynamicGridLineCell*> m_mapNodeToCell;
	HWND m_hWndParent;
	BOOL m_bStretchToContain,m_bSplitterRealtimeDrag;
	CSize m_szDeltaPendingChildNegotiateRecalc;
	CSize m_szMinCachedForStretch,m_szMaxCachedForStretch;
	DWORD m_dwMinMaxFlagsForStretch;
	SECLNMemMgr m_mgrVirtualSplitters;
	static SizingAlgorithm m_DefSizingAlgorithm;
	
	// Undoable Node Cached values
	SECDynGridInsertConstraints m_UndoNodeConstraints;
	SECLayoutNode* m_pUndoableRemovedNode;

	// Implementation Member Functions

	// AddLayoutNode helper functions
	virtual void PostProcessAddNode(SECLayoutNode* pNode,
							SECDynGridInsertConstraints& InsertConstraint);		
	virtual SECLNDynamicGridLineCell* CreateNewCell(SECLayoutNode* pNode,
							const SECDynGridInsertConstraints& InsertConstraint);
	virtual BOOL RemoveExistingCell(SECLayoutNode* pNode);
	virtual BOOL ResolveInsertionPosition(SECLayoutNode* pNodeToAdd,
							const SECDynGridInsertConstraints& InsertConstraint);
	virtual POSITION GetNodePosFromIndex(int nIndex,BOOL& bAfter);
	virtual BOOL RemoveInsertionPosition(SECLayoutNode* pNodeToRemove);

	// RemoveLayoutNode helper functions
	virtual void PostProcessRemoveNode(SECLayoutNode* pNodeToRemove);

	// Logic for resolving splitter parenting on new node addition
	virtual BOOL SetVSplittersOnAdd(SECLayoutNode* pNewNode);
	virtual BOOL SetVSplitterBetween2Nodes(SECLayoutNode* pNodePrev,
										SECLayoutNode* pNewNode,
										SECLayoutNode* pNextNode);
	virtual BOOL SetVSplitterAdjacentNodes(SECLayoutNode* pNodeFirst,
										SECLayoutNode* pNodeSecond);

	// Logic for resolving splitter parenting on node removal
	virtual BOOL SetVSplittersOnRemove(SECLayoutNode* pRemoveNode);
	virtual BOOL RemoveVSplitterBetween2Nodes(SECLayoutNode* pNodePrev,
										SECLayoutNode* pRemoveNode,
										SECLayoutNode* pNextNode);
	virtual BOOL RemoveVSplitterAdjacentNodes(SECLayoutNode* pNodeFirst,
										SECLayoutNode* pNodeSecond);

	// Layout Utility Functions
	virtual UINT CalcTotalVSplitterSize(SECLayoutNode* pExcludeNode=NULL);
	virtual BOOL SizeCellsToFit(SECLayoutNode* pExcludeNode=NULL);
	virtual BOOL SizeCellsToFit(UINT nSizeToFit,SECLayoutNode* pExcludeNode=NULL);
	virtual UINT CalcCurrentCellSize(UINT& nCurrentCellSize,SECLayoutNode* pExcludeNode=NULL);
	virtual BOOL SizeCellsToFitAllEqually(int nNeededDelta,UINT nCells,SECLayoutNode* pExcludeNode=NULL);
	virtual BOOL SizeCellsToFitOneDirection(int nNeededDelta,
										UINT nCells,
										BOOL bFirstToLast,
										SECLayoutNode* pExcludeNode=NULL);
	virtual BOOL ClipCellSizesToFit(int nNeededDelta,BOOL bFirstToLast);
	virtual BOOL ApplyCellPositions() { return ApplyCellPositions(GetCurrentRect()); }										
	virtual BOOL ApplyCellPositions(const CRect& rectDesired);
	virtual BOOL SetVirtualSplitterBoundingRanges(SECLayoutNode* pNodeStart,
										SECLayoutNode* pNodeStop);
	virtual int CalcMinSumTable(CUIntArray& arrMinSumTable,
										SECLayoutNode* pNodeStart,
										SECLayoutNode* pNodeStop);
	virtual CRect CalcRangeBoundingRect(SECLayoutNode* pNodeStart,
										SECLayoutNode* pNodeStop);

	// OnNotifySplitterMovement helper functions
	virtual BOOL LocateSplitterPanes(SECLNVirtualSplitter* pSplitter,
										SECLayoutNode** ppNodeBefore,
										SECLayoutNode** ppNodeAfter);
	virtual int SlideDynamicCellSizes(SECLayoutNode* pNodeRelative,
										int nChange,						
										BOOL bIncreasing,					
										SECLayoutNode** ppInvalidateBound);
	virtual BOOL RealizeNodeRange(SECLayoutNode* pInvalidateStart,
										SECLayoutNode* pInvalidateStop);

	// Utility Worker Functions
	virtual BOOL GetNextAndPrevNodes(SECLayoutNode* pNodeReference,
										SECLayoutNode** ppPrevNode,
										SECLayoutNode** ppNextNode);
	virtual void SetNodeRectWithinMinMax(SECLayoutNode* pNode,CRect& rcNode);
	virtual void ClearCellList();
	virtual BOOL TestHitBeforeOrAfter(const CRect& rectNode,const CPoint& ptHit);
	virtual BOOL AdjustNewRectWithPendingDeltas(CRect& rectNew);
	virtual BOOL GetNodeNumericPos(SECLayoutNode* pNode,UINT& nNodePos,UINT& nNodeCount);
	
	// Undo-Redo workers
	virtual int UndoRestoreLayoutNode(SECLayoutNode* pNode,SECDynGridInsertConstraints& cnstr);
	stingray::foundation::SECObjectMemoryManager_T<SECDynGridInsertConstraints> m_mgrUndoCnstr;							
	CTypedPtrMap<CMapPtrToPtr,SECLayoutNode*,SECDynGridInsertConstraints*> m_mapNodeToUndoCnstr;

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:

	// Friend Class Declarations
#ifdef SECLAYOUTNODE_EXTENDED_DIAGNOSTICS
	friend class SECLNDiagnostics;			// Debug Diagnostic Support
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


#endif //__SECLNDYNAMIC_GRID_LINE_H__
