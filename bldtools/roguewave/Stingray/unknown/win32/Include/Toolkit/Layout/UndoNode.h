/////////////////////////////////////////////////////////////////////////////
// UndoNode.h : Declaration of basic Layout Mgr Undo functionality.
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
// Description:  Declaration of basic Layout Mgr Undo functionality.
//

// Provides very simply undo/redo functionality of basic layout mgr
// operations. Not intended to be the end all, be all undo architecture,
// but rather an isolated solution to a basic problem (esp. useful for
// the docking extensions of the layout mgr, but can still be used
// in a generic fashion).

#ifndef __SEC_LAYOUT_MGR_UNDO_FUNCTION_H__
#define __SEC_LAYOUT_MGR_UNDO_FUNCTION_H__

#ifdef WIN32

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
// ISECUndoableNode

// Interface for limited layout node undo/redo function.

class ISECUndoableNode {
public:
	virtual ~ISECUndoableNode() {}
	virtual ISECUndoableNode* QueryOptimalUndoNode()=0;
	virtual int UndoableRemoveLayoutNode(SECLayoutNode* pNodeToRemove)=0;
	virtual int RestoreLastRemoveLayoutNode()=0;
	virtual int RestoreRemoveLayoutNode(SECLayoutNode* pNode)=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECDefUndoableNode

// Default implementation of ISECUndoableNode. Must be used as a mixin
// class to a SECLayoutNode derived object.

class SECDefUndoableNode : public ISECUndoableNode {
public:
	SECDefUndoableNode();
	virtual ~SECDefUndoableNode() {}
	virtual ISECUndoableNode* QueryOptimalUndoNode() { return this; }
	virtual int UndoableRemoveLayoutNode(SECLayoutNode* pNodeToRemove);
	virtual int RestoreLastRemoveLayoutNode();
	virtual int RestoreRemoveLayoutNode(SECLayoutNode* pNode);

protected:
	SECLayoutNode* m_pNodeRemoved,*m_pNodeRestoreRemoveInsertAfter;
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

#endif	//__SEC_LAYOUT_MGR_UNDO_FUNCTION_H__
