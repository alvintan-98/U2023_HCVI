/////////////////////////////////////////////////////////////////////////////
// LocalMsgDragTask.h : Declaration of SECLocalDragDropTask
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
// Description:  Declaration of SECLocalDragDropTask 
//

#ifndef __SEC_LOCAL_DRAG_DROP_TASK_H__
#define __SEC_LOCAL_DRAG_DROP_TASK_H__

#ifdef WIN32

// Header Includes
#include "toolkit\DragDrop\StartDragCore.h"
#include "toolkit\DragDrop\DragBase.h"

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
// SECLocalDragDropTask

// Implementation of SECDragDropTaskBase that provides drag/drop
// functionality by virtue of mouse capture and a local message loop.

// Templatized base class passed in should be SECWndListener derived!

template <class ListenerBaseClass>
class SECLocalDragDropTask_T :  public SECStartDragCore_T<ListenerBaseClass>,
								public SECDragDropTaskBase
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECLocalDragDropTask_T() {}
	virtual ~SECLocalDragDropTask_T() {}

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Operations

	// Overrides

protected:	
	virtual BOOL TestDragStartPoint(UINT nKeyFlags,const CPoint& ptScreenDragTest);
	virtual BOOL OnStartDragDrop(UINT nKeyFlags,
								const CPoint& ptScreenLButtonDown,
								const CPoint& ptScreenMouseMove);
	virtual BOOL OnDragDropToggleEvent(UINT nKeyFlags,
								const CPoint& ptScreenEvent);

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECLocalDragDropTask_T)
	//}}AFX_VIRTUAL

protected:
	virtual BOOL StartTracking(UINT& nKeyFlags,CPoint& ptScreenDrag);
	virtual BOOL TrackMessageLoop(UINT& nKeyFlags,CPoint& ptScreenDrag);
	virtual BOOL OnTrackMouseMove(UINT nKeyFlags,const CPoint& ptScreenMove);

private:

};

typedef SECLocalDragDropTask_T<stingray::foundation::SECWndListener> SECLocalDragDropTask;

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

#endif  //__SEC_LOCAL_DRAG_DROP_TASK_H__
