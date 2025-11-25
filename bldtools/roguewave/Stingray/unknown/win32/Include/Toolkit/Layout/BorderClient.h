/////////////////////////////////////////////////////////////////////////////
// BorderClient.h : Declaration of SECLNBorderClient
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
// Description:  Declaration of SECLNBorderClient class
//
// $Header: $
// $NoKeywords: $

//
// Unlike SECLNBorder, SECLNBorderClient is designed to contain 
// up to 5 layout node children, configured in one of the following
// configurations:
//
// Top-Bottom, Left-Right:		Left-Right, Top-Bottom:
// -------------				-------------
// |     T     |				|   | T |   |
// |-----------|				|   |---|   |
// | L | C | R |				| L | C | R |
// |-----------|				|   |---|   |
// |     B     |				|   | B |   |
// -------------				-------------
//
// Upon resize, this algorithm will attempt to preserve the existing
// sizes (although not positions) of L,R,T,B, at the expense of
// the client area. If a min/max size is reached on the client, though,
// the the L,T,R,B nodes are shrinked/grown as needed, while accounting
// for their min/max sizes as well. If no accomodation can be made,
// then clipping will result.

#ifndef __SECLAYOUT_BORDER_CLIENT_H__
#define __SECLAYOUT_BORDER_CLIENT_H__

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

// Types

// Forward Declarations

/////////////////////////////////////////////////////////////////////////////
// ISECLNBorderClientEventRcvr

// Mixin interface to receive event notifications from the border client layout

class ISECLNBorderClientEventRcvr {
public:
	virtual ~ISECLNBorderClientEventRcvr() {}

protected:
	virtual void OnClientRectChanged(const CRect& rcNewClient)=0;

	friend class SECLNBorderClient;
};

/////////////////////////////////////////////////////////////////////////////
// SECLNBorderClient

class SECLNBorderClient : public SECLayoutNode
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLNBorderClient();
	virtual ~SECLNBorderClient();

	// Attributes
	//	...Publicly accessible member variables...
	enum BorderAlgorithm {
		TopBottomLeftRight,			// top/bottom get priority, then left/right
		LeftRightTopBottom			// left/right get priority, then top/bottom
		};
	enum BorderPosition { Top, Bottom, Left, Right, Client };

	// Accessors
	//	...Get and Set functions...
	void SetBorderAlgorithm(BorderAlgorithm alg) 	{ m_BorderAlg=alg; }
	BorderAlgorithm GetBorderAlgorithm() 			{ return m_BorderAlg; }
	void SetEventRecvr(ISECLNBorderClientEventRcvr* pEventRcvr) { m_pEventRcvr=pEventRcvr; }
	ISECLNBorderClientEventRcvr* GetEventRcvr() { return m_pEventRcvr; }
	virtual BOOL LocatePositionFromNode(SECLayoutNode* pNode,BorderPosition& position);
	virtual SECLayoutNode* LocateNodeFromPosition(BorderPosition position);

	// Operations
	virtual int AddLayoutNode(SECLayoutNode* pNode,BorderPosition position);

	// Overrides
	virtual int AddLayoutNode(SECLayoutNode* pNode);
	virtual int RemoveLayoutNode(SECLayoutNode* pNode);

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	// SECLayoutNode override
	virtual CRect OnRecalcLayout(const CRect& rectDesired,
								 BOOL bChildNegotiate,BOOL bStrictRecalc);

	// Border calculation
	virtual CRect RecalcBorderRects(const CRect& rectParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	SECLayoutNode* m_pNodeTop,*m_pNodeBottom,*m_pNodeLeft,*m_pNodeRight;
	SECLayoutNode* m_pNodeClient;
	BorderAlgorithm	m_BorderAlg;
	ISECLNBorderClientEventRcvr* m_pEventRcvr;

	// Implementation Member Functions

	// Insertion/Removal Logic
	virtual BOOL GetAutoInsertPosition(BorderPosition& position);
	virtual BOOL AddBorderNode(SECLayoutNode* pNode,BorderPosition position);
	virtual BOOL RemoveBorderNode(SECLayoutNode* pNode);

	// Layout Calculation Logic
	virtual CRect RecalcBorderRectsTBLR(const CRect& rectParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual CRect RecalcBorderRectsLRTB(const CRect& rectParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);

	virtual BOOL SetClientRectWithinMinMax(
								const CRect& rectParent,CRect& rcClient,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual void AdjustClientRectOneDimension(
								SECLayoutNode* pBorderBefore,
								SECLayoutNode* pBorderAfter,
								const CRect& rectParent,
								CRect& rcClient,int nDelta,
								BOOL bHorzAdjust);
	virtual void BoundClientInsideParent(CRect& rcClient,
								const CRect& rectParent);
	virtual void ResetNodeRectsAroundClient(const CRect& rcClient,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual BOOL NegotiatePreferredChildNodeRects(const CRect& rcParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual BOOL NegotiatePreferredChildNodeRectsTBLR(const CRect& rcParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual BOOL NegotiatePreferredChildNodeRectsLRTB(const CRect& rcParent,
								CRect& rcTop,CRect& rcBottom,
								CRect& rcLeft,CRect& rcRight);
	virtual void ApplyChildNodeRects(const CRect& rcClient,
								const CRect& rcTop,
								const CRect& rcBottom,
								const CRect& rcLeft,
								const CRect& rcRight);


	// Utility Functions
	virtual float NormalizeBorderSizeIfTooLarge(int nFitSize,int nSize1,int nSize2);
	virtual CRect CalcClientRect(CRect rcTop,CRect rcBottom,CRect rcLeft,CRect rcRight);
	virtual void GetBorderRects(CRect& rcTop,CRect& rcBottom,CRect& rcLeft,CRect& rcRight);
	virtual void GetAdjustedBorderRect(SECLayoutNode* pNode,CRect& rcNode);

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//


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


#endif //__SECLAYOUT_BORDER_CLIENT_H__
