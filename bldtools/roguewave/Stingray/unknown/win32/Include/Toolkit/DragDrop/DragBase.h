/////////////////////////////////////////////////////////////////////////////
// DragBase.h : Declaration of SEC Drag-Drop Base framework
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
// Description:  Declaration of SEC Drag-Drop Base framework
//

#ifndef __SEC_DRAG_DROP_BASE_H__
#define __SEC_DRAG_DROP_BASE_H__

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
// ISECDragDropFeature

// Drag-Drop feature interface.
// This interface serves as the base for specific drag drop utilizations.
// For example, a toolbar button drag drop feature could be one derived
// implementation. Docking windows could be another.

class ISECDragDropFeature {
public:
	virtual BOOL TestDragStartPoint(UINT nKeyFlags,const CPoint& ptScreenDragTest)=0;
	virtual BOOL InitiateDrag(UINT nKeyFlags,const CPoint& ptScreenDragStart)=0;
	virtual BOOL TrackDrag(UINT nKeyFlags,const CPoint& ptScreenMove)=0;
	virtual BOOL EndDrag(UINT nKeyFlags,const CPoint& ptScreenDragEnd,BOOL bDoDrop)=0;
	virtual BOOL DragDropToggleEvent(UINT nKeyFlags,const CPoint& ptScreenEvent)=0;
};

/////////////////////////////////////////////////////////////////////////////
// SECDragDropTaskBase

// Drag-Drop framework base.
// This class serves as the base for specific drag-drop implementations.
// Examples: one implementation for OLE based drag and drop. Local message
// loop based drag/drop could be another.
// This base does little more than delegate particular events (fired by
// the derived implementations) to the aggregated drag/drop feature
// (similar to the "Bridge" Design Pattern).
// This separation of the drag/drop implementation from the drag/drop
// utilization allows us to very the actual implementation of drag/drop
// (local msg loop, OLE, or other) completely independently of the
// utilization of this mechanism (toolbar button drag/drop, docking windows,
// splitter movement, etc.)

class SECDragDropTaskBase {
public:
	// Construnction/Initialization
	SECDragDropTaskBase() {}
	virtual ~SECDragDropTaskBase() {}

	// Get/Set. Avoid using Get if possible, as this implementation
	// is really intended to be used via the virtual functions!
	ISECDragDropFeature* GetDragDropFeature()				{ return m_pDragDropFeature; }
	void SetDragDropFeature(ISECDragDropFeature* pFeature)  { m_pDragDropFeature=pFeature; }

	// Drag/Drop events
	virtual BOOL TestDragStartPoint(UINT nKeyFlags,const CPoint& ptScreenDragTest) 
			{ ASSERT(m_pDragDropFeature); 
			  return m_pDragDropFeature->TestDragStartPoint(nKeyFlags,ptScreenDragTest); }
	virtual BOOL InitiateDrag(UINT nKeyFlags,const CPoint& ptScreenDragStart)
			{ ASSERT(m_pDragDropFeature); 
			  return m_pDragDropFeature->InitiateDrag(nKeyFlags,ptScreenDragStart); }
	virtual BOOL TrackDrag(UINT nKeyFlags,const CPoint& ptScreenNew) 
			{ ASSERT(m_pDragDropFeature); 
			  return m_pDragDropFeature->TrackDrag(nKeyFlags,ptScreenNew); }
	virtual BOOL EndDrag(UINT nKeyFlags,const CPoint& ptScreenDragEnd,BOOL bDoDrop) 
			{ ASSERT(m_pDragDropFeature); 
			  return m_pDragDropFeature->EndDrag(nKeyFlags,ptScreenDragEnd,bDoDrop); }
	virtual BOOL DragDropToggleEvent(UINT nKeyFlags,const CPoint& ptScreenEvent) 
			{ ASSERT(m_pDragDropFeature); 
			  return m_pDragDropFeature->DragDropToggleEvent(nKeyFlags,ptScreenEvent); }


private:
	// Derived classes should not directly access to the aggregate 
	// feature, use the virtual member functions instead.
	ISECDragDropFeature* m_pDragDropFeature;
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

#endif	//__SEC_DRAG_DROP_BASE_H__
