/////////////////////////////////////////////////////////////////////////////
// DockFactory.h : Declaration of SECLayoutDockFactory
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
// Description:  Declaration of SECLayoutDockFactory
//

//
// SECLayoutDockFactory
// This helper class is used primarility to automate many of the common
// tasks involved in allocating and configuring docking layout managers. It is also
// very useful for encapsulating all memory management required
// for the numerous dynamic node attachments for complex docking 
// layout configurations.
// 

#ifndef __SECLAYOUT_DOCK_FACTORY_H__
#define __SECLAYOUT_DOCK_FACTORY_H__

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

// Types

// Forward Declarations

/////////////////////////////////////////////////////////////////////////////
// Factory Creation Objects

// These templatized classes are provided as an alternate to the CObject 
// IMPLEMENT_DYNCREATE mechanism for creating runtime objects based on 
// class name information (necessary since SECLayoutNode is provided as 
// a true mixin base class, and is thus not CObject derived).
// Note that we are providing multiple derived classes here to insure
// the proper type safety of the CreateObject return value.

typedef stingray::foundation::SECClassFactory<SECLayoutNodeDCBase> SECLayoutNodeBaseDCClassFactory;

/////////////////////////////////////////////////////////////////////////////
// Macros

// Convenience macros for layout runtime class passing (note the use
// of templates to break the CObect dependency)

#define NODEDC_CLASS(cls)	stingray::foundation::SECClassFactory_T<cls,SECLayoutNodeDCBase>()
#define NODEBP(pNode) 		(SECLayoutNode**)(&pNode)		// Node "Back Pointer" macro
		
/////////////////////////////////////////////////////////////////////////////
// SECLayoutDockFactory

//@doc SECLayoutDockFactory 
//@class Docking Layout Node object creation factory
//@comm This extension of SECLayoutFactory is provided to support
// creation and initialization of dockable layout node objects.
//@BASE public | SECLayoutFactory
//@xref <c SECLayoutFactory>
class SECLayoutDockFactory : public SECLayoutFactory
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:
	//@access Public Interface

	// Initialization/Destruction
	SECLayoutDockFactory();
	virtual ~SECLayoutDockFactory();

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Operations

	// Class-Factory functions:
	// These members allocate, create, and attach specific layout mgr
	// objects for easy use	by the calling class. Note: the pointer returned
	// should *NOT* be deallocated by the caller. This class will handle all
	// necessary memory management.

	//@access Dockable Gripper Wrapper Creation

	//@cmember 
	/* Create a dockable gripper wrapper object */
	virtual SECLayoutNode* CreateDockingWrapper(CWnd* pParentWnd,
									SECLayoutNode* pNodeToWrap,
									LPCTSTR lpszTitle=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable gripper wrapper object */
	virtual SECLayoutNode* CreateDockingWrapper(CWnd* pParentWnd,
									const SECLayoutNodeBaseDCClassFactory& classWrapper, 	
									SECLayoutNode* pNodeToWrap,
									LPCTSTR lpszTitle=NULL,
									DWORD dwGripperStyle=0);								

	//@access Dockable Node Creation

	//@cmember 
	/* Create a dockable layout node */
	virtual SECLayoutNode* CreateDockableNode(CWnd* pParentWnd,
									const SECLayoutNodeClassFactory& classNode, 
									LPCTSTR lpszTitle=NULL,
									SECLayoutNode** ppNode=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable layout node */
	virtual SECLayoutNode* CreateDockableNode(SECLayoutNode* pParentNode,
									CWnd* pParentWnd,
									const SECLayoutNodeClassFactory& classNode, 
									LPCTSTR lpszTitle=NULL,
									SECLayoutNode** ppNode=NULL,
									DWORD dwGripperStyle=0);

	//@access Dockable DC based Node Creation

	//@cmember 
	/* Create a dockable device context based layout node */
	virtual SECLayoutNode* CreateDockableNodeDC(CWnd* pParentWnd,
									LPCTSTR lpszTitle=NULL,
									SECLayoutNode** ppNodeDC=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable device context based layout node */
	virtual SECLayoutNode* CreateDockableNodeDC(CWnd* pParentWnd,
									const SECLayoutNodeDCClassFactory& classNodeDC, 
									LPCTSTR lpszTitle=NULL,
									SECLayoutNode** ppNodeDC=NULL,
									DWORD dwGripperStyle=0);

	//@access Dockable HWND based Node Creation

	//@cmember 
	/* Create a dockable HWND based layout node. */
	virtual SECLayoutNode* CreateDockableNodeWnd(UINT nIDAttachWnd,CWnd* pParentWnd,
									LPCTSTR lpszTitle=NULL,
									BOOL bAutoScale=FALSE,
									SECLayoutNode** ppNodeWnd=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable HWND based layout node. */
	virtual SECLayoutNode* CreateDockableNodeWnd(UINT nIDAttachWnd,CWnd* pParentWnd,
									const SECLayoutNodeWndClassFactory& classNodeWnd, 
									LPCTSTR lpszTitle=NULL,
									BOOL bAutoScale=FALSE,
									SECLayoutNode** ppNodeWnd=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable HWND based layout node. */
	virtual SECLayoutNode* CreateDockableNodeWnd(CWnd* pAttachWnd,CWnd* pParentWnd,
									LPCTSTR lpszTitle=NULL,
									BOOL bAutoScale=FALSE,
									SECLayoutNode** ppNodeWnd=NULL,
									DWORD dwGripperStyle=0);

	//@cmember 
	/* Create a dockable HWND based layout node. */
	virtual SECLayoutNode* CreateDockableNodeWnd(CWnd* pAttachWnd,CWnd* pParentWnd,
									const SECLayoutNodeWndClassFactory& classNodeWnd, 
									LPCTSTR lpszTitle=NULL,
									BOOL bAutoScale=FALSE,
									SECLayoutNode** ppNodeWnd=NULL,
									DWORD dwGripperStyle=0);

	// Utility functions:

	//---------------------------------------------------------------------//
	// 							 Overridables							   //
	//---------------------------------------------------------------------//
protected:
	//@access Overridables

	//---------------------------------------------------------------------//
	// 						Protected Implementation					   //
	//---------------------------------------------------------------------//
protected:

	// Implementation Member Functions
	virtual BOOL ApplyScaleToChildren(CWnd* pParentWnd);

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


#endif //__SECLAYOUT_DOCK_FACTORY_H__
