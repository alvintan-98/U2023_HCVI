/////////////////////////////////////////////////////////////////////////////
// DockSizeNode.h : Declaration of SECLNSizableDockBorder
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
// Description:  Declaration of SECLNSizableDockBorder class
//

#ifndef __SEC_LAYOUT_NODE_DOCK_SIZABLE_BORDER_H__
#define __SEC_LAYOUT_NODE_DOCK_SIZABLE_BORDER_H__

// Header Includes
#include "toolkit\layout\SizeNode.h"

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
// SECLNSizableDockBorder
//
//
// SECLayoutNode + others (see SizeNode.h header)
//		|
// SECLNSizable	ISECDockEventReceiver
//		|			|
//	  SECLNSizableDockBorder
//	

class SECLNSizableDockBorder : 	public SECLNSizable,
								public ISECDockEventReceiver {
								
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLNSizableDockBorder();
	virtual ~SECLNSizableDockBorder();

	// Attributes
	//	...Publicly accessible member variables...
	enum DockSide { top, bottom, left, right };

	// Accessors
	//	...Get and Set functions...
	void SetDockingSide(DockSide side) { m_DockSide=side; }
	DockSide GetDockingSide() { return m_DockSide; }

	// Operations

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	// ISECDockEventReceiver implementation
	virtual BOOL OnNotifyDockingEventComplete(SECLayoutNode* pNodeDocked,
							SECLayoutNode* pParentBeforeDock,
							SECLayoutNode* pParentAfterDock,
							SECLayoutNode* pTargetLN,
							SECLNMemMgr* pGarbageCollector);

	// SECLNSizable overrides
	virtual void OnNotifySplitterMovement(SECLNVirtualSplitter* pSplitter,
										int nDeltaX,int nDeltaY);

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Variables
	DockSide m_DockSide;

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

//
// SEC Extension DLL
// Reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR


#endif //__SEC_LAYOUT_NODE_DOCK_SIZABLE_BORDER_H__
