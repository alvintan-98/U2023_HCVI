/////////////////////////////////////////////////////////////////////////////
// OleDragTask.h : Declaration of SECOleDragDropTask_T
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
// Description:  Declaration of SECOleDragDropTask_T 
//

#ifndef __SEC_OLE_DRAG_DROP_TASK_H__
#define __SEC_OLE_DRAG_DROP_TASK_H__

#ifdef WIN32

// Header Includes
#include <afxole.h>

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
// SECOleDragDropTask_T

// Implementation of SECOleDragDropTask that provides drag/drop
// functionality by virtue of mouse capture and a local message loop.

// Templatized base class passed in should be SECWndListener derived!

template <class ListenerBaseClass>
class SECOleDragDropTask_T : public SECStartDragCore_T<ListenerBaseClass>, 
							 public SECDragDropTaskBase
{
	//---------------------------------------------------------------------//
	// 						   Public Interface							   //
	//---------------------------------------------------------------------//
public:

	// Initialization/Destruction
	SECOleDragDropTask_T() {}
	virtual ~SECOleDragDropTask_T() {}

	// Attributes
	//	...Publicly accessible member variables...

	// Accessors
	//	...Get and Set functions...

	// Operations

	// Overrides

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(SECOleDragDropTask_T)
	//}}AFX_VIRTUAL

protected:
	//---------------------------------------------------------------------//
	// 						  Base Class Overrides						   //
	//---------------------------------------------------------------------//

	virtual BOOL TestDragStartPoint(UINT nKeyFlags,const CPoint& ptScreenDragTest);
	virtual BOOL OnStartDragDrop(UINT nKeyFlags,
								const CPoint& ptScreenLButtonDown,
								const CPoint& ptScreenMouseMove);
	virtual BOOL OnDragDropToggleEvent(UINT nKeyFlags,const CPoint& ptScreenEvent);
};

typedef SECOleDragDropTask_T<stingray::foundation::SECWndListener> SECOleDragDropTask;

/////////////////////////////////////////////////////////////////////////////
// SECOleDragSource

class SECOleDropSource : public COleDropSource {
public:
	SECOleDropSource(SECDragDropTaskBase* pDragTask);
	virtual ~SECOleDropSource() {}

	// overrides
	virtual SCODE QueryContinueDrag( BOOL bEscapePressed, DWORD dwKeyState );

protected:
	SECDragDropTaskBase* m_pDragTask;
};

/////////////////////////////////////////////////////////////////////////////
// SECOleDropTarget

class SECOleDropTarget : public COleDropTarget
{
public:

	// Initialization/Destruction
	SECOleDropTarget();
	virtual ~SECOleDropTarget();

	// Get/Set the associated drag/drop feature for this adjunct to
	// SECOleDragDropTask_T (a SECDragDropTaskBase that uses a 
	// ISECDragDropFeature object).
	void SetDragDropFeature(ISECDragDropFeature* pFeature)	{ m_pDragDropFeature=pFeature; }
	ISECDragDropFeature* GetDragDropFeature() 				{ return m_pDragDropFeature; }

	// Overrides
	virtual DROPEFFECT OnDragOver( CWnd* pWnd, COleDataObject* pDataObject, 
									DWORD dwKeyState, CPoint point );
protected:

	// Implementation Member Variables
	ISECDragDropFeature* m_pDragDropFeature;

	// Implementation Member Functions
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

#endif  //__SEC_OLE_DRAG_DROP_TASK_H__
