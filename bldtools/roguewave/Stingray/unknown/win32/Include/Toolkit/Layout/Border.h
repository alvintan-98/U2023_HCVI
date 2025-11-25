/////////////////////////////////////////////////////////////////////////////
// Border.h : Declaration of SECLNBorder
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
// Description:  Declaration of SECLNBorder class
//
// $Header: $
// $NoKeywords: $

//
// SECLNBorder
// This simple layout algorithm allows construction of a border
// around 1 (and only 1) child layout node.
// 

#ifndef __SECLAYOUT_BORDER_H__
#define __SECLAYOUT_BORDER_H__

// Header Includes

#ifndef __SECLAYOUTNODE_H__
#include "toolkit\layout\layoutnd.h"
#endif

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
// SECLNBorder_T

//
// Base class must be derived from SECLayoutNode!
//

template <class Base>
class SECLNBorder_T : public Base
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLNBorder_T() { 
		m_nBorderLeft=m_nBorderRight=m_nBorderTop=m_nBorderBottom=0; 
		m_nPendingDeltaTop=m_nPendingDeltaBottom=m_nPendingDeltaLeft=m_nPendingDeltaRight=0;		
		}
	virtual ~SECLNBorder_T() {}

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Operations
	void ClearBorderMargins();
	void SetBorderMargins(UINT nAll);
	void SetBorderMargins(UINT nLeftRight,UINT nTopBottom);

	// These 2 functions must be inlined for proper template expansion
	void SetBorderMargins(UINT nLeft,UINT nTop,UINT nRight,UINT nBottom) {
			m_nBorderLeft=nLeft; m_nBorderTop=nTop;
			m_nBorderRight=nRight; m_nBorderBottom=nBottom;
			}
	void GetBorderMargins(UINT& nLeft,UINT& nTop,UINT& nRight,UINT& nBottom) {
			nLeft=m_nBorderLeft; nTop=m_nBorderTop;
			nRight=m_nBorderRight; nBottom=m_nBorderBottom;
			}
	
	// Fetch the contained node upon which this border surrounds.
	virtual SECLayoutNode* GetContainedNode();

	// Query the current node child count
	virtual int GetBorderNodeChildCount();

	// Overrides
	virtual int AddLayoutNode(SECLayoutNode* pNode);
	virtual int RemoveLayoutNode(SECLayoutNode* pNode);
	virtual void SetPreferredRect(const CRect& rectPreferred);
	virtual void GetPreferredRect(CRect& rectPreferred);

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	virtual CRect OnRecalcLayout(const CRect& rectDesired,
								 BOOL bChildNegotiate,BOOL bStrictRecalc);
	virtual void OnRecalcChild(SECLayoutNode* pChild,const CRect& rcChild);								 

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Functions
	virtual void ResetBorderMinMaxSize();
	virtual void AdjustNewRectWithPendingDeltas(CRect& rectNew);
	virtual void NegotiateNewRectWithContainedNode(CRect& rectNew);

	// Implementation Member Variables
	UINT m_nBorderLeft,m_nBorderRight,m_nBorderTop,m_nBorderBottom;
	BOOL m_bHorizontal;
	CRect m_rectDrawLeft,m_rectDrawTop,m_rectDrawBottom,m_rectDrawRight;
	int m_nPendingDeltaTop,m_nPendingDeltaBottom,m_nPendingDeltaLeft,m_nPendingDeltaRight;

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//


	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:

};

/////////////////////////////////////////////////////////////////////////////
// SECLNBorder

typedef SECLNBorder_T<SECLayoutNode> SECLNBorder;

/////////////////////////////////////////////////////////////////////////////

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SECLAYOUT_BORDER_H__
