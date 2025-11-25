/////////////////////////////////////////////////////////////////////////////
//@doc CODComponentTracker 
//@module OdCompTracker.h | Interface of the <c CODComponentTracker> class.
//
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
//
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
//
// Author: Jeff Boenig
// <nl>Created: 3/98
//
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODCOMPTRACKER_H__
#define __ODCOMPTRACKER_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODComponentTracker;   // forward reference

#ifndef __ODCOMPONENTPOS_H__
#include "Views\OdComponentPos.h"
#endif

///////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODComponentTrackerSet | An <c CCArray_T> of <c CODComponentTracker> pointers.
typedef sfl::CCArray_T<CODComponentTracker*,CODComponentTracker*> CODComponentTrackerSet;

//@type CODComponentTrackerIterator | An <c Iterator_T> for <c CODComponentTracker> collections.
typedef sfl::Iterator_T<CODComponentTracker*> CODComponentTrackerIterator;

/////////////////////////////////////////////////////////////////////////////
// CODComponentTracker

//@class Used to track an object on the screen.
//@base public | CObject
class CODComponentTracker : public CObject
{
	DECLARE_SERIAL(CODComponentTracker)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODComponentTracker(CODComponent* pComp = NULL);
	//@cmember
	/* Destructor. */
	virtual ~CODComponentTracker();

	//@cmember
	/* Sets the component to track. */
	void SetComponent(CODComponent* pComp);
	//@cmember
	/* Gets the tracked component. */
	CODComponent* GetComponent();

	//@cmember
	/* Moves the component by an offset. */
	virtual void Translate(int nOffsetX, int nOffsetY);
	//@cmember
	/* Rotates the component about a point. */
	virtual void Rotate(int nAngle, OD_CONTROL_POINT nControlPoint = OD_CENTER, CSize sizeAspectRatio = odg_sizeDefaultAspectRatio);
	//@cmember
	/* Scales the component in reference to a point. */
	virtual void Scale(float fScaleX, float fScaleY, OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Moves one of the component's vertices. */
	virtual OD_MOVEVERTEX_RC MoveVertex(int nVertexIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Draws tracking to a DC. */
	void Track(CDC* pDC);

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

// Attributes
protected:
	//@cmember
	/* Pointer to component to track. */
	CODComponent* m_pComp;
	//@cmember
	/* Pointer to component position object. */
	CODComponentPosition* m_pCompPos;
};

///////////////////////////////////////////////////////////////////////////
// CODComponentTracker inline methods

//@mfunc Constructs a component tracker object.
//@parm Pointer to a component to track.
inline CODComponentTracker::CODComponentTracker(CODComponent* pComp)
{
	m_pComp = NULL;
	m_pCompPos = NULL;
	SetComponent(pComp);
}

//@mfunc Return a pointer the component this object is tracking.
//@rdesc Pointer to a component.
inline CODComponent* CODComponentTracker::GetComponent()
{
	return m_pComp;
}

//@mfunc Draws the tracking of a component to a DC.
//@rdesc void
//@parm The DC used for drawing.
inline void CODComponentTracker::Track(CDC* pDC)
{
	ASSERT_VALID(pDC);

	if (m_pComp != NULL)
	{
		m_pComp->PushParentTransforms();
		m_pComp->Track(pDC);
		m_pComp->PopParentTransforms();

#ifdef _DEBUG
		if (CODGlobal::GetDebugDraw())
		{
			m_pComp->TrackBounds(pDC);
			m_pComp->TrackRgn(pDC);
			m_pComp->TrackVertices(pDC);
		}
#endif
	}
}

/////////////////////////////////////////////////////////////////////////////
// CODComponentSetTracker

//@class CODComponentSetTracker
//@base public | CObject
class CODComponentSetTracker : public CObject
{
	DECLARE_SERIAL(CODComponentSetTracker)

public:
	//@cmember
	/* Constructor. */
	CODComponentSetTracker();
	//@cmember
	/* Destructor. */
	virtual ~CODComponentSetTracker();

	//@cmember
	/* Sets the set of tracked components. */
	void SetComponents(CODComponentSet* pCompSet);
	//@cmember
	/* Sets the set of components dependant on tracked components. */
	void SetDepComponents(CODComponentSet* pCompSet);

	//@cmember
	/* Gets the alignment rectangle for the set of components. */
	CRect GetAlignRect() const;

	//@cmember
	/* Gets the anchor point for the tracking. */
	CPoint GetAnchorPoint() const;
	//@cmember
	/* Sets the anchor point for the tracking. */
	void SetAnchorPoint(OD_CONTROL_POINT ctlPoint);

	//@cmember
	/* Removes all components from the set of tracked components. */
	void RemoveAll();

	//@cmember
	/* Tracks a movement operation. */
	void TrackMovement(CDC* pDC, int nOffsetX, int nOffsetY);
	//@cmember
	/* Tracks a rotation operation. */
	void TrackRotation(CDC* pDC, int nAngle, CSize sizeAspectRatio = odg_sizeDefaultAspectRatio);
	//@cmember
	/* Tracks a scaling operation. */
	void TrackScaling(CDC* pDC, float fScaleX, float fScaleY, OD_CONTROL_POINT nControlPoint);
	//@cmember
	/* Tracks a vertex move operation. */
	OD_MOVEVERTEX_RC TrackVertexMove(CDC* pDC, int nVertexIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Draws tracking to a DC. */
	void DrawTracking(CDC* pDC);
	//@cmember
	/* Erases the old component tracking. */
	void EraseTracking(CDC* pDC);

	//@cmember
	/* Get the current update rectangle in logical units. */
	CRect GetUpdateRect() const;

protected:
	//@cmember
	/* The number of components being tracked. */
	int m_nTrackingSize;
	//@cmember
	/* Array of CODComponentTracker objects, one per component, which 
	   track individual components. */
	CODComponentTracker* m_pArrTracking;

	//@cmember
	/* The number of dependants being tracked. */
	int m_nTrackingDepSize;
	//@cmember
	/* Array of CODComponentTracker objects, one per component, which 
	   track individual dependants of components. */
	CODComponentTracker* m_pArrTrackingDep;
	//@cmember
	/* The entire set of components being tracked and updated. */
	CODComponentTrackerSet m_setTrackingUpdate;

	//@cmember
	/* The combined regions of all tracked components. */
	CODRgn m_rgn;
	//@cmember
	/* The alignment rectangle of the tracked components. */
	CRect m_rcAlign;
	//@cmember
	/* Scaling control point. */
	OD_CONTROL_POINT m_ctlPoint;
	//@cmember
	/* TRUE if tracking a single port */
	BOOL m_bSinglePort;

	//@cmember
	/* Puts symbols in notification map so they are not notified 
	   of connection moves. */
	void PutSymbolsInMap(CODConnectionMap& mapNotified);
	//@cmember
	/* Gets symbols from notification map. */
	void GetSymbolsFromMap(CODConnectionMap& mapNotified);
	//@cmember
	/* Allocates an array of CODComponentTracker objects for the 
	   primary components being tracked. */
	void AllocTrackingArray(const int nSize);
	//@cmember
	/* Allocates an array of CODComponentTracker objects for 
	   dependants of the primary components being tracked. */
	void AllocTrackingDepArray(const int nSize);
};

///////////////////////////////////////////////////////////////////////////
// CODComponentSetTracker inline methods

//@mfunc Gets the alignment rectangle for the set of components.
//@rdesc Rectangle that defines the alignment bounds of the components.
inline CRect CODComponentSetTracker::GetAlignRect() const
{
	return m_rcAlign;
}

//@mfunc Sets the control point to use for the anchor during scaling or movement.
//@rdesc void
//@parm The control point to use.
inline void CODComponentSetTracker::SetAnchorPoint(OD_CONTROL_POINT ctlPoint)
{
	m_ctlPoint = ctlPoint;
}

//@mfunc Erases the component tracking drawing.
//@rdesc void
//@parm The DC on which the tracking is to be erased.
inline void CODComponentSetTracker::EraseTracking(CDC* pDC)
{
	DrawTracking(pDC);
	m_setTrackingUpdate.RemoveAll();
}

//@mfunc Allocates an array of CODComponentTracker objects for the
//    primary components being tracked.
//@rdesc void
//@parm Number of components to be tracked.
inline void CODComponentSetTracker::AllocTrackingArray(const int nSize)
{
	if (m_pArrTracking != NULL)
	{
		delete[] m_pArrTracking;
		m_pArrTracking = NULL;
	}

	m_nTrackingSize = nSize;

	if (m_nTrackingSize > 0)
	{
		m_pArrTracking = new CODComponentTracker[m_nTrackingSize];
	}
}

//@mfunc Allocates an array of CODComponentTracker objects for
//    dependants of the primary components being tracked.
//@rdesc void
//@parm Number of dependants to be tracked.
inline void CODComponentSetTracker::AllocTrackingDepArray(const int nSize)
{
	if (m_pArrTrackingDep != NULL)
	{
		delete[] m_pArrTrackingDep;
		m_pArrTrackingDep = NULL;
	}

	m_nTrackingDepSize = nSize;

	if (m_nTrackingDepSize > 0)
	{
		m_pArrTrackingDep = new CODComponentTracker[m_nTrackingDepSize];
	}
}

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODCOMPTRACKER_H__

///////////////////////////////////////////////////////////////////////////
