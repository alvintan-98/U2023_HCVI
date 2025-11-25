/////////////////////////////////////////////////////////////////////////////
// SizeNode.h : Declaration of SECLNSizable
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
// Description:  Declaration of SECLNSizable class
//

#ifndef __SEC_LAYOUT_NODE_SIZABLE_H__
#define __SEC_LAYOUT_NODE_SIZABLE_H__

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
#pragma warning(disable:4097)
#endif 

// Forward Declarations

// Types

// Size Border flags for ShowSizeBorders function
#define SEC_LAYOUT_NODE_SIZE_NONE	0x0000
#define SEC_LAYOUT_NODE_SIZE_TOP	0x0001
#define SEC_LAYOUT_NODE_SIZE_BOTTOM	0x0002
#define SEC_LAYOUT_NODE_SIZE_LEFT	0x0004
#define SEC_LAYOUT_NODE_SIZE_RIGHT	0x0008
#define SEC_LAYOUT_NODE_SIZE_HORZ	SEC_LAYOUT_NODE_SIZE_LEFT | SEC_LAYOUT_NODE_SIZE_RIGHT
#define SEC_LAYOUT_NODE_SIZE_VERT	SEC_LAYOUT_NODE_SIZE_TOP | SEC_LAYOUT_NODE_SIZE_BOTTOM
#define SEC_LAYOUT_NODE_SIZE_ALL	SEC_LAYOUT_NODE_SIZE_HORZ | SEC_LAYOUT_NODE_SIZE_VERT

/////////////////////////////////////////////////////////////////////////////
// SECLNSizable
//
//
//	SECLayoutNode	ISECParentOfNegotiableChildNode
//		|					|
//		SECLNBorder	SECParentOfNegotiableChildNode I	SECVirtualSplitterObserver
//			|		|	---------------------------------|	
//			SECLNSizable
//

// Decorator node to add dynamic sizing capability to a child layout.
//
//  Example:
// 	Undecorated node:	   Decorated Node:
//	-------------------   -------------------
//  |                 |   |               | |
//  |                 |   |               | |
//  |                 |   |	         <----| |---->
//  |                 |   |               | |
//  |                 |   |               | |
//  -------------------   -------------------
//
// 	Where the decorated node has a bounding splitter on its right
//  side, allowing dynamic adjustment of its width.


class SECLNSizable : 	public SECLNBorder,
						public SECParentOfNegotiableChildNode,
						public ISECVirtualSplitterObserver
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLNSizable();
	virtual ~SECLNSizable();

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Operations
	virtual BOOL InitSizeBorders(CWnd* pParent,BOOL bRealtimeDrag,DWORD dwSizeBorderFlags=0);
	void SetVirtualSizingBounds(const CRect& rectBounds,BOOL bDoRecalc=TRUE);
	CRect GetVirtualSizingBounds() { return m_rcVirtBounds; }
	virtual void ShowSizingSplitters(BOOL bShow,BOOL bRealtimeDrag,BOOL bRecalcRealize);

	// SECLayoutNode overrides
	virtual int AddLayoutNode(SECLayoutNode* pNode);
	virtual int RemoveLayoutNode(SECLayoutNode* pNode);

	// SECLNBorder overrides
	virtual SECLayoutNode* GetContainedNode();
	virtual int GetBorderNodeChildCount();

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

	// Object Allocation
	virtual SECLNVirtualSplitter* CreateVirtualSplitter() { return new SECLNVirtualSplitter; }

	// SECLNBorder override
	virtual void NegotiateNewRectWithContainedNode(CRect& rectNew);

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	SECLNVirtualSplitter* m_pVSplitTop,*m_pVSplitBottom,*m_pVSplitLeft,*m_pVSplitRight;
	SECLayoutNode* m_pContainedNode;
	DWORD m_dwSizeBorderFlags,m_dwCachedBorderFlagsForHideRestore;
	CWnd* m_pParentWnd;
	CRect m_rcVirtBounds;
	BOOL m_bSelfInitiatedNegotiateRecalc;

	// Implementation Member Functions
	virtual SECLNVirtualSplitter* CreateSplitterIfNeeded(CWnd* pParent,
												SECLNVirtualSplitter* pSplitter,
												BOOL bRealtimeDrag,
												BOOL bHorzOrientation);
	virtual SECLNVirtualSplitter* DestroySplitterIfPresent(SECLNVirtualSplitter* pSplitter);
	virtual void RecalcSplitterPositions(const CRect& rectDesired);
	int GetSplitterCount();

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:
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


#endif //__SEC_LAYOUT_NODE_SIZABLE_H__
