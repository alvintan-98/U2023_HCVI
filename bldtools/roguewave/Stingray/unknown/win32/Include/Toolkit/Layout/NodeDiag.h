/////////////////////////////////////////////////////////////////////////////
// NodeDiag.h : Layout Node Debug Diagnostic Routines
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
// Description:  Layout Node Debug Diagnostic Routines
//

#ifndef __SEC_LAYOUT_NODE_DIAGNOSTIC_ROUTINES__
#define __SEC_LAYOUT_NODE_DIAGNOSTIC_ROUTINES__

// Utility Macro for node dump
#ifdef SECLAYOUTNODE_EXTENDED_DIAGNOSTICS
#define SEC_NODE_DUMP(PNODE) { SECLNDiagnostics diag; diag.DumpNodeTree(PNODE); } 
#else
#define SEC_NODE_DUMP(PNODE)
#endif

// All debug routines in this file should be considered "Private"
// and are subject to change in future versions of Objective Toolkit.

#ifdef _DEBUG
#ifdef SECLAYOUTNODE_EXTENDED_DIAGNOSTICS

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
// SECLNDiagnostics

class SECLNDiagnostics {
public:
	SECLNDiagnostics() {}
	virtual ~SECLNDiagnostics() {}

	virtual BOOL DumpNodeTree(SECLayoutNode* pRootNode);

protected:
	virtual void DumpNodeTreeHelper(SECLayoutNode* pParent,CString strPreface);
	virtual void DumpNodeInfo(SECLayoutNode* pNode,SECLayoutNode* pParent);
	virtual void DumpDynGridNode(SECLayoutNode* pNode);
	virtual void DumpPreorderTraversal(SECLayoutNode* pRootNode);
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

#endif // SECLAYOUTNODE_EXTENDED_DIAGNOSTICS
#endif // _DEBUG

#endif //__SEC_LAYOUT_NODE_DIAGNOSTIC_ROUTINES__
