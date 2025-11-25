/////////////////////////////////////////////////////////////////////////////
// DockMgr.h : Declaration of SECLNDockingMgr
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
// Description:  Declaration of SECLNDockingMgr class
//

//
// SECLNDockingMgr
// 

#ifndef __SECLAYOUT_DOCKING_MGR_H__
#define __SECLAYOUT_DOCKING_MGR_H__

// Header Includes
#include "toolkit\Layout\Container.h"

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

// Forward declarations
class ISECLNContainer;
class SECDockingNodeConstraints;

// Derived object manager class to search for SECLayoutNode objects
// across multiple child object managers.
class SECDockMgrMemMgr : public stingray::foundation::SECObjectMemoryManager_T<SECLNMemMgr> {
public:
	virtual SECLNMemMgr* GetNodeMgr(SECLayoutNode* pNode);
	virtual UINT GetNumZeroSizedMgrs();
};

/////////////////////////////////////////////////////////////////////////////
// SECLNDockingMgr

class SECLNDockingMgr 
{
public:
	SECLNDockingMgr();
	virtual ~SECLNDockingMgr();

	// Node-container registration. Note these functions will automatically manage
	// the memory of the container object passed in! Use care not to cache container
	// pointers, but rather to call the Get/Locate functions below as needed.
	BOOL RegisterRootLayoutNode(SECLayoutNode* pRootNode,ISECLNContainer* pContainer);
	BOOL RemoveRootRegisteredLayoutNode(SECLayoutNode* pNode);

	// Get a temporary pointer to the current container associated with a particular node.
	ISECLNContainer* GetRegisteredNodeContainer(SECLayoutNode* pRegNode);
	ISECLNContainer* LocateNodeOwnerContainer(SECLayoutNode* pChildNode);

	// Query if a particular container is currently managed by this mgr.
	BOOL IsContainerManaged(ISECLNContainer* pContainer) { return m_MemMgrCntrs.IsManaged(pContainer); }
	BOOL IsRegisteredNode(SECLayoutNode* pNodeTest);

	// Get a list of all the root level nodes registered with this docking mgr.
	void GetRegisteredRootNodeList(SECLayoutNodePtrList& listRootNodes);

	// Request a new memory manager object to be associated with a new root
	// level node. Unless otherwise specified, this object will go out of scope
	// when this docking mgr goes out of scope.
	virtual SECLNMemMgr* CreateNewNodeMemMgr(SECLayoutNode* pRootNodeRequestingMgr);
	virtual BOOL DeleteNodeMemMgr(SECLayoutNode* pRootNodeReqDelete,SECLNMemMgr* pLNMemMgr);
	BOOL IsMemMgrCreatedByDockMgr(SECLNMemMgr* pMgr) { return m_MemMgrOfNodeMemMgrs.IsManaged(pMgr); }

	// Send a docking event notification the relevant node tree branches.
	virtual BOOL SendDockingEventNotification(SECLayoutNode* pNodeDocked,
							SECLayoutNode* pParentBeforeDock,
							SECLayoutNode* pTargetLN,
							SECLNMemMgr* pGarbageCollector);

	// Utility function to fetch the origin offset of the node passed in.
	virtual BOOL GetNodeOriginOffset(const CPoint& ptScreen,SECLayoutNode* pNode,CSize& szOffset);

	// Docking Constraint Lookup
	virtual BOOL SetDockingNodeConstraint(SECLayoutNode* pNode,SECDockingNodeConstraints* pConstraint);
	virtual BOOL ClearDockingNodeConstraint(SECLayoutNode* pNode);
	virtual SECDockingNodeConstraints* GetDockingNodeConstraint(SECLayoutNode* pNode,
											BOOL bCreateNew=FALSE);

	// Locate container at top of z-order
	virtual ISECLNContainer* GetContainerTopZOrder(const CPoint& ptScreenTest);

	// Reset parent container link
	virtual BOOL ResetDockedNodeParenting(SECLayoutNode* pNode);

protected:

	//
	// Member Functions
	//
	virtual BOOL SECLNDockingMgr::SendDockingEventNotificationRecurse(
							SECLayoutNode* pRecurseNode,
							SECLayoutNode* pNodeDocked,
							SECLayoutNode* pParentBeforeDock,
							SECLayoutNode* pParentAfterDock,
							SECLayoutNode* pTargetLN,
							SECLNMemMgr* pGarbageCollector);

	virtual void GetRegWndCntrs(CTypedPtrList<CPtrList,SECLNHwndContainer*>& listWndCntrs);
	virtual SECLNHwndContainer* FindHwndInCntr(HWND hWndFind,
							const CTypedPtrList<CPtrList,SECLNHwndContainer*>& listWndCntrs);

	//
	// Member Variables
	//

	// Container Map
	CTypedPtrMap<CMapPtrToPtr,SECLayoutNode*,ISECLNContainer*> m_mapRegNodeToContainer;
	stingray::foundation::SECObjectMemoryManager_T<ISECLNContainer> m_MemMgrCntrs;

	// Node docking constraint map
	CTypedPtrMap<CMapPtrToPtr,SECLayoutNode*,SECDockingNodeConstraints*> m_mapNodeToDockConstraint;
	stingray::foundation::SECObjectMemoryManager_T<SECDockingNodeConstraints> m_MemMgrDockConstraints;

	// Roots can request the docking mgr for a new mem mgr. This object will
	// clean up the storage on deletion of the docking mgr.
	SECDockMgrMemMgr m_MemMgrOfNodeMemMgrs;

#ifdef SECDOCK_EXTENDED_DIAGNOSTICS
public:
	// Internal diagnostic tools
	void DumpInfoAllAssocNodes();
	void DumpNodeInfoChildren(SECLayoutNode* pParent,CString strPreface);
	void DumpNodeInfo(SECLayoutNode* pNode);
#endif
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


#endif //__SECLAYOUT_DOCKING_MGR_H__
