/////////////////////////////////////////////////////////////////////////////
// DockListn.h : Declaration of SECDockingListener_T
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
// Description:  Declaration of SECDockingListener_T 
//
// $Header: $
// $NoKeywords: $

#ifndef __SEC_DOCKING_LISTENER_H__
#define __SEC_DOCKING_LISTENER_H__

#ifdef WIN32

// Header Includes
#include "toolkit\Layout\LayListn.h"
#include "toolkit\DragDrop\LocalMsgDragTask.h"
#include "toolkit\DragDrop\OleDragTask.h"
#include "toolkit\Layout\Docking\DragDrop\DragDropDockFeat.h"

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

typedef SECLocalDragDropTask_T<SECLayoutWndListener> SECLocalDockingDragDropTask;
typedef SECOleDragDropTask_T<SECLayoutWndListener> SECOleDockingDragDropTask;

// Forward Declarations
class SECLNDockingMgr;
class ISECLNContainer;

/////////////////////////////////////////////////////////////////////////////
// ISECDockingListenerConfig

// Common interface for configuration reset.

class ISECDockingListenerConfig {
public:
	virtual ~ISECDockingListenerConfig() {}
	virtual void SetAutoRegister(BOOL bAutoRegister)=0;
	virtual BOOL GetAutoRegister()=0;
	virtual void ClearListener()=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECDockingListener_T

// ListenerClass must be derived from SECWndListener!

template <class ListenerBaseClass>
class SECDockingListener_T : public ListenerBaseClass,
							 public ISECDockingListenerConfig
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:
	// Initialization/Destruction
	SECDockingListener_T() {
		m_pMgr=NULL;
		m_bAutoRegister=TRUE;
		m_pDockFeature=NULL;
		}
	virtual ~SECDockingListener_T() {
		if(m_pMgr)
			m_pMgr->RemoveRootRegisteredLayoutNode(m_pLayoutNode);
		if(m_pDockFeature)
			delete m_pDockFeature;
		}

	// Implementation of ISECDockingListenerConfig
	virtual void SetAutoRegister(BOOL bAutoRegister) { m_bAutoRegister=bAutoRegister; }
	virtual BOOL GetAutoRegister() { return m_bAutoRegister; }
	virtual void ClearListener();

	// These overrides will automate much of the docking manager registration
	virtual BOOL AutoInit(SECLayoutNode* pRootNode,CWnd* pParent,
							BOOL bDialogProc=TRUE,
							BOOL bDoRecalc=TRUE,
							BOOL bInitUsingWindowRect=FALSE);
	virtual BOOL AutoInit(SECLayoutNode* pRootNode,CWnd* pParent,
							SECLNDockingMgr* pMgr,BOOL bDialogProc=TRUE,
							BOOL bDoRecalc=TRUE,
							BOOL bInitUsingWindowRect=FALSE);

protected:
	// overridable for custom AutoInit initialization step.
	virtual void PerformCustomInit(CWnd*) {}
	virtual SECDragDropDockingFeature* CreateDockingFeature() { return new SECDragDropDockingFeature; }

	SECDragDropDockingFeature* m_pDockFeature;
	SECLNDockingMgr* m_pMgr;
	BOOL m_bAutoRegister;
};

/////////////////////////////////////////////////////////////////////////////
// SECDockingListener

// Docking Listener for use with local message loop based drag/drop

class SECDockingListener : public SECDockingListener_T<SECLocalDockingDragDropTask>
{
public:
	// Set threshold to initiate drag on initial lbutton down
	virtual void PerformCustomInit(CWnd*) { m_fDragThresholdDistance=0.0f; }
};

/////////////////////////////////////////////////////////////////////////////
// SECOleDockingListener

// Docking Listener for use with OLE based drag/drop

class SECOleDockingListener : public SECDockingListener_T<SECOleDockingDragDropTask>
{
protected:
	virtual void PerformCustomInit(CWnd* pParentWnd);
	SECOleDropTarget m_DockOleDropTarget;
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

#endif  //__SEC_DOCKING_LISTENER_H__
