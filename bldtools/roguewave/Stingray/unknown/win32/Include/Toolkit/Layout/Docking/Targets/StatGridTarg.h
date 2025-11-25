/////////////////////////////////////////////////////////////////////////////
// StatGridTarg.h : Declaration of SECDockLNGrid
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
// Description:  Declaration of SECDockLNGrid class
//

//
// SECDockLNGrid
// 

#ifndef __SECLAYOUT_DOCK_GRID_H__
#define __SECLAYOUT_DOCK_GRID_H__

// Header Includes
#include "toolkit\Layout\Grid.h"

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

// Forward Declarations

/////////////////////////////////////////////////////////////////////////////
// SECDockLNGrid

//
// SECLayoutNode	ISECDockTarget			ISECUndoableNode
//		| 			|							|
//		SECLNGrid	SECDefDockTargetBase	SECDefUndoableNode
//				|	|		--------------------|		
//				SECDockLNGrid

class SECDockLNGrid : 	public SECLNGrid, 
						public SECDefDockTargetBase,
						public SECDefUndoableNode
{															
protected:									
	// Override of docking insertion logic (common to both
	// prediction and actual docking logic)
	virtual BOOL InsertDockingNode(SECLayoutNode* pNodeInsert,
								const CPoint& ptNodeInsert,
								const CPoint& ptScreenInsert,
								BOOL bTrueDock,
								SECLNDockingMgr* pDockMgr,
								const SECDockInProgressInfo& DockingInfo);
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


#endif //__SECLAYOUT_DOCK_GRID_H__
