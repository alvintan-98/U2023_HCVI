/////////////////////////////////////////////////////////////////////////////
// NodeDC.h : Declaration of SECLayoutNodeDC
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
// Description:  Declaration of SECLayoutNodeDC
//

//
// SECLayoutNodeDC class (see also SECLayoutNode base class)
// This derivation of SECLayoutNode provides the implementation
// for DC drawing in the layout node tree.
//

#ifndef __SECLAYOUTNODEDC_H__
#define __SECLAYOUTNODEDC_H__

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
// SECLayoutNodeDCBase

//@doc SECLayoutNodeDCBase
//@class Layout node that supports layout of Device-Context based rendered images.
//@comm
// This class is provided as a mechanism to layout nodes based on DC drawing
// (for example MVC ViewPorts), rather than tied to a specific HWND
//@BASE public | SECLayoutNode
class SECLayoutNodeDCBase : public SECLayoutNode
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLayoutNodeDCBase() {
		m_hWndOwner=NULL;
	}
	virtual ~SECLayoutNodeDCBase() {}

	// Attributes
	virtual int GetDeferWindowCount() { return 1; }	// insure a realize call
	virtual BOOL IsNodeAttached() { return (BOOL)(SEC_INT)(m_hWndOwner); }

	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	//@access Accessors

	//@cmember
	/* Set the HWND owner of this DC-based node */
	virtual void SetNodeOwnerHWND(HWND hWndOwner) { m_hWndOwner=hWndOwner; }

	//@cmember
	/* Get the HWND owner of this DC-based node */
	HWND GetNodeOwnerHWND() 		 	  { return m_hWndOwner; }

	// Operations
	virtual BOOL RealizeNodeHelper(HDWP* phDWP,HDC hDC);	
	virtual void EraseNodeBkgnd(BOOL bRecurse=TRUE,HDC hDC=NULL);
	virtual void PaintNode(BOOL bRecurse=TRUE,HDC hDC=NULL);

	static BOOL CalcInvalidateRects(const CRect& rcOld,const CRect& rcNew,
						CRect& rcEraseTop,CRect& rcEraseBottom,
						CRect& rcEraseLeft,CRect& rcEraseRight);

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	//@access Overridables

	//@cmember
	/* Override to provide the appropriate rendered image in the provided rectangle */
	virtual void OnDrawNode(HDC hDC,const CRect& rcNodeDraw);

	virtual void OnInvalidateRect(const CRect& rectInvalid,BOOL bDoErase);	

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	HWND m_hWndOwner;

	// Implementation Member Functions

	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	//---------------------------------------------------------------------//
	// 						Private Implementation						   //
	//---------------------------------------------------------------------//
private:
};

/////////////////////////////////////////////////////////////////////////////
// SECLayoutNodeDC

// Logical extension of SECLayoutNodeDCBase to provide hideable node support.
// This functionality is not automatically built into the SECLayoutNodeDCBase
// base due to an architectural necessity in the advanced docking extensions
// to break out the ISECHideableNode interface support (necessary to avoid
// interface duplicity in some of the templatized base class implementations).
// The base implementation is an internal implementation detail, though,
// and use of the SECLayoutNodeDC derived class should be safe for 
// external usage.

class SECLayoutNodeDC : public SECLayoutNodeDCBase,
					  	public SECDefHideableNode {
protected:						  
	// SECLayoutNodeDCBase override
	virtual void PaintNode(BOOL bRecurse=TRUE,HDC hDC=NULL);

	// SECDefHideableNode override
	virtual BOOL OnShowNode(BOOL bShow);							  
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


#endif //__SECLAYOUTNODEDC_H__
