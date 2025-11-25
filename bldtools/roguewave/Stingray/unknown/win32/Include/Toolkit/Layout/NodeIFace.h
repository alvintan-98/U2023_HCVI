/////////////////////////////////////////////////////////////////////////////
// NodeIFace.h : Declaration of basic layout manager utility interfaces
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
// Authors:      Mark Isham
// Description:  Declaration of basic basic layout manager utility interfaces
//

#ifndef __SEC_NODE_IFACES_H__
#define __SEC_NODE_IFACES_H__

#ifdef WIN32

// Header Includes
#include "toolkit\layout\Container.h"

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
// ISECParentOfNegotiableChildNode

class ISECParentOfNegotiableChildNode {
public:
	ISECParentOfNegotiableChildNode() {}

	// A child node will call this function on a parent when that child 
	// has just adjusted to a new size, and is requesting the parent
	// recalc it's layout to accomodate this changed size.
	// If container parm is defined, window will be properly recalc'd to
	// accomodate the change in child size (if applicable). Can be NULL.
	virtual BOOL RecalcOnChildSize(BOOL bWalkParentChain,ISECLNContainer* pContainer=NULL)=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECParentOfNegotiableChildNode

// Default implementation of ISECParentOfNegotiableChildNode

class SECParentOfNegotiableChildNode : public ISECParentOfNegotiableChildNode {
public:
	virtual BOOL RecalcOnChildSize(BOOL bWalkParentChain,ISECLNContainer* pContainer=NULL);
};

/////////////////////////////////////////////////////////////////////////////
// ISECHideableNode

class ISECHideableNode {
public:
	virtual ~ISECHideableNode() {}
	
	// Show/hide with optional ref-counting
	// Ref counting allows original caller to override internal show/hide commands.
	// Set TRUE to override the ref-count and show/hide regardless.
	virtual BOOL ShowNode(BOOL bShow,BOOL bResetRefCount=FALSE,BOOL bRecurse=TRUE)=0;
	virtual BOOL GetNodeVisible()=0;
	
protected:
	// This overridable is called when ref-count has been resolved,
	// and its time for a node to actually change its state
	virtual BOOL OnShowNode(BOOL bShow)=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECDefHideableNode

// Default implementation of ISECHideableNode

class SECDefHideableNode : public ISECHideableNode {
public:
	SECDefHideableNode();
	virtual BOOL ShowNode(BOOL bShow,BOOL bResetRefCount=FALSE,BOOL bRecurse=TRUE);
	virtual BOOL GetNodeVisible() { return m_bVisible; }
	
protected:
	virtual BOOL OnShowNode(BOOL bShow);
	
protected:
	int m_nShowRefCount;
	BOOL m_bVisible;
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

#endif	//__SEC_NODE_IFACES_H__
