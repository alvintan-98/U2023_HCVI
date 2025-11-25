/////////////////////////////////////////////////////////////////////////////
// OdRulerWrapper.h : CODRulerWrapper_T template class.
//
// Stingray Software Extension Classes
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Toolkit Class Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Toolkit product.
//
// Author:       Jeff Boenig
// Description:  Wrapper class for adding rulers to a viewport.
//
// $Header: /ActiveViews/Include/OdRulerWrapper.h 11    12/09/99 1:28p Georgef $
// $NoKeywords: $
#pragma once

#ifndef __ODRULERWRAPPER_H__
#define __ODRULERWRAPPER_H__

#ifndef __MVCWRAPPER_H__
#include "Foundation\Mvc\MvcWrapper.h"
#endif

#ifndef __ODRULERCOMP_H__
#include "Views\OdRulerComp.h"
#endif

#ifndef __MOUSELISTENER_H__
#include <Foundation\Events\MouseListener.h>
#endif

using stingray::foundation::YAXIS_UP;
using stingray::foundation::YAXIS_DOWN;
using stingray::foundation::MvcWrapper_T;

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODRulerWrapper_T
//
//@class This template class decorates a <c CODViewport> with a horizontal
// and vertical ruler in the left and top margins. This class maintains
// a pointer to a <c CODRulerComponent> for both the horizontal and
// vertical ruler. The virtual methods <mf CODRulerWrapper_T::CreateHorizontalRuler>
// and <mf CODRulerWrapper_T::CreateVerticalRuler> are used to create
// the horizontal and vertical rulers. These methods can be overriden by
// derived classes in order to supply a CODRulerComponent derivative for
// one or both rulers. The rectangle area formed by the intersection of the
// horizontal and vertical rulers is filled by a <c CODComponent> object that
// is created by <mf CODRulerWrapper_T::CreateRulerIntersection>. By default,
// the ruler intersection is a <c CODRectComponent>. As with the ruler
// components, derived classes can override the creation of the intersection
// component and supply any type of CODComponent derivative.
//
// The ruler components can be accessed using <mf CODRulerWrapper_T::GetHorizontalRuler>
// and <mf CODRulerWrapper_T::GetVerticalRuler>. Line, fill, and font properties
// can be set on the horizontal and vertical rulers using these accessor
// methods. For example, one can use the following syntax -
//
// GetHorizontalRuler()->SetValue(OD_PROP_FILL+OD_FILL_COLOR, RGB(0,255,0));
//
// to set the color of the horizontal ruler to green.
//
// One or both of the rulers can be hidden by setting the visible flag on
// the ruler component. A given ruler will also be invisible if its
// create method returns NULL. The function <mf CODRulerWrapper_T::SetRulerVisible>
// is a convenience function that calls <mf CODComponent::SetVisible> for
// a specified ruler to show or hide it.
//
// The <mf CODRulerWrapper_T::SetRulerWidth> method can be used to set the
// width of the rulers in real-world measurements. The measurement is
// converted into logical units using <mf IODRuler::MeasureToLog> and used
// to set the height of the horizontal ruler and the width of the
// vertical ruler.
// 
// The <mf CODRulerWrapper_T::CalcMargins> method also uses the ruler width to
// determine the left and top margin values for the viewport wrapper. Note
// that <mf CODRulerWrapper_T::CalcMargins> must convert the logical units into
// device units using LPtoDP, so it cannot be called until the viewport
// is connected to a valid window.
//
// The function <mf CODRulerWrapper_T::RulerTrackPoint> draws a vertical line on
// the horizontal ruler and a horizontal line on the vertical ruler to track
// a given point in the viewport. It is called as mouse move events are
// received, in order to track the current position of the mouse. The function
// <mf CODRulerWrapper_T::RulerTrackRect> is similar to RulerTrackPoint, but
// it projects a given rectangle in the viewport onto the rulers. This class
// overrides <mf CODViewport::TrackMovement> and <mf CODViewport::EraseTracking>
// and calls RulerTrackRect in order to project the bounding rectangle of
// the moving components onto the rulers.
//
//@tcarg class | base_t | The class of the visual part to derive from.
//@base public | MvcWrapper_T
//@base public | MouseAdapter
//
template<class base_t>
class CODRulerWrapper_T : public MvcWrapper_T<base_t>, public sfl::CMouseAdapter
{
// Construction/Destruction
public:

	//@cmember
	/* Construct a ruler wrapper. */
	CODRulerWrapper_T();

	//@cmember
	/* Destructor. */
	virtual ~CODRulerWrapper_T();

// Attributes
protected:

	//@cmember
	/* Width of rulers in real world units. */
	CODMeasure m_mRulerWidth;

	//@cmember
	/* Horizontal ruler component. */
	CODRulerComponent* m_pHorzRuler;

	//@cmember
	/* Vertical ruler component. */
	CODRulerComponent* m_pVertRuler;

	//@cmember
	/* Ruler intersection component. */
	CODComponent* m_pRulerIntersection;

	//@cmember
	/* Boolean that indicates if ruler tracking is enabled or disabled. */
	BOOL m_bRulerTrackingEnabled;

	//@cmember
	/* Color used for tracking on rulers. */
	COLORREF m_crRulerTracking;

	//@cmember
	/* Last point the was tracked on the ruler. */
	CPoint m_ptLastTrackingPoint;

	//@cmember
	/* Flag to indicate if ruler tracking must be erased. */
	BOOL m_bEraseRulerTrackingPoint;

	//@cmember
	/* Last rectangle that was tracked on the ruler. */
	CRect m_rcLastTrackingRect;

	//@cmember
	/* Flag to indicate if ruler tracking must be erased. */
	BOOL m_bEraseRulerTrackingRect;

// Operations
public:

	//@cmember
	/* Create the horizontal ruler component. */
	virtual CODRulerComponent* CreateHorizontalRuler(IODRuler* pIRuler);

	//@cmember
	/* Create the vertical ruler component. */
	virtual CODRulerComponent* CreateVerticalRuler(IODRuler* pIRuler);

	//@cmember
	/* Create the ruler intersection component. */
	virtual CODComponent* CreateRulerIntersection();

	//@cmember
	/* Return a pointer to the horizontal ruler component. */
	CODRulerComponent* GetHorizontalRuler();

	//@cmember
	/* Return a pointer to the vertical ruler component. */
	CODRulerComponent* GetVerticalRuler();

	//@cmember
	/* Return a pointer to the ruler intersection component. */
	CODComponent* GetRulerIntersection();

	//@cmember
	/* Set the horizontal and vertical ruler width using a measurement. */
	virtual void SetRulerWidth(const CODMeasure& mRulerWidth);

	//@cmember
	/* Turn visibility for a given ruler on or off. */
	void SetRulerVisible(const int nOrientation, const BOOL bVisible);

	//@cmember
	/* Sets a flag that indicates whether ruler tracking is enabled or disabled. */
	void EnableRulerTracking(const BOOL bEnable);

	//@cmember
	/* Set the color used for ruler tracking. */
	void SetRulerTrackingColor(const COLORREF crCursorTracking);

	//@cmember
	/* Draw the rulers to a device context. */
	virtual void DrawRulers(CDC* pDC);

	//@cmember
	/* Draw the ruler intersection to a device context. */
	virtual void DrawRulerIntersection(CDC* pDC);

	//@cmember
	/* Prepare a device context for either the horizontal or vertical ruler. */
	virtual void PrepareRulerDC(CDC* pDC, const int nOrientation);

	//@cmember
	/* Prepare a device context to draw the ruler intersection component. */
	virtual void PrepareRulerIntersectionDC(CDC* pDC);

	//@cmember
	/* Calculate the margins based on the ruler width. */
	CRect CalcMargins();

	//@cmember
	/* Draw projection of a given point in the viewport onto the rulers. */
	virtual void RulerTrackPoint(CDC* pDC, const CPoint& pt);

	//@cmember
	/* Draw projection of a given rectangle in the viewport onto the rulers. */
	virtual void RulerTrackRect(CDC* pDC, const CRect& rect);

// Overrides
public:

	//@cmember
	/* Creates the viewport and optional controller. */
	virtual BOOL Create(CWnd* pWnd, sfl::MvcVisualPart* pContainer);

	//@cmember
	/* Convert any real-world measurements, such as points, 
	   to logical units using the given device context. */
	virtual void CalculateLogicalUnits(CDC* pDC);

	//@cmember
	/* Set the virtual origin of the viewport in logical units. */
	virtual void SetVirtualOrigin(int x,int y);

	inline void SetVirtualOrigin(const CPoint& ptVirtualOrg)
	{
		SetVirtualOrigin(ptVirtualOrg.x, ptVirtualOrg.y);
	}

	//@cmember
	/* Set the virtual size of the viewport in logical units. */
	virtual void SetVirtualSize(int cx,int cy);

	//@cmember
	/* Set the virtual size of the viewport in logical units. */
	inline void SetVirtualSize(const CSize& szVirtual)
	{
		SetVirtualSize(szVirtual.cx, szVirtual.cy);
	}

	//@cmember
	/* Set the width and height of the viewport in the device units. */
	virtual CSize SetSize(int cx, int cy);

	//@cmember
	/* Set the width and height of the viewport in the device units. */
	inline CSize SetSize(const CSize& sz)
	{
		return SetSize(sz.cx, sz.cy);
	}

	//@cmember
	/* Invalidate the specified visual component. */
	virtual void InvalidateVisual(sfl::IVisual* pVisual, BOOL bErase = TRUE, BOOL bRepairNow = FALSE);

	//@cmember
	/* Invalidates the specified rectangle of this viewport in logical coordinates. */
	virtual void InvalidateRect(const CRect& rcLog, BOOL bErase = TRUE, BOOL bRepairNow = FALSE);

	//@cmember
	/* Draw the viewport and rulers to a device context. */
	virtual void Draw(CDC* pDC);

	//@cmember
	/* Erases the viewport contents. */
	virtual void Erase(CDC* pDC);

	//@cmember
	/* Handle mouse move events. */
	virtual bool OnMouseMove(UINT nFlags, POINT pt);

	//@cmember
	/* Draws the tracking for components that are being moved. */
	virtual BOOL TrackMovement(CODComponentSetTracker* pSetTracker, int nOffsetX, int nOffsetY);

	//@cmember
	/* Draws the tracking for components that are being scaled. */
	virtual void TrackScaling(CODComponentSetTracker* pSetTracker, float fScaleX, float fScaleY,
	                          OD_CONTROL_POINT nControlPoint);

	//@cmember
	/* Draws the tracking for a component whose vertex is being moved. */
	virtual OD_MOVEVERTEX_RC TrackMovingVertex(CODComponentSetTracker* pSetTracker, int nVertexIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Draw tracking for a set of components. */
	virtual void EraseTracking(CODComponentSetTracker* pSetTracker);
};

//@mfunc Construct a ruler wrapper.
//@comm Calls <mf CODRulerWrapper_T::CreateHorizontalRuler>, <mf CODRulerWrapper_T::CreateVerticalRuler>,
// and <mf CODRulerWrapper_T::CreateRulerIntersection> to create the ruler components. Sets
// tracking color to black and calls <mf CODRulerWrapper_T::SetRulerWidth> with a value of
// 0.20 inches.
template<class base_t>
CODRulerWrapper_T<base_t>::CODRulerWrapper_T() :
	m_pHorzRuler(NULL),
	m_pVertRuler(NULL),
	m_pRulerIntersection(NULL),
	m_ptLastTrackingPoint(0,0),
	m_rcLastTrackingRect(0,0,0,0),
	m_bRulerTrackingEnabled(TRUE),
	m_bEraseRulerTrackingPoint(FALSE),
	m_bEraseRulerTrackingRect(FALSE),
	m_mRulerWidth(OD_INCHES, 0.18f)
{
	SetRulerTrackingColor(RGB(0,0,0));
}

//@mfunc Destructor.
//@comm Deletes the ruler components.
template<class base_t>
CODRulerWrapper_T<base_t>::~CODRulerWrapper_T()
{
	delete m_pHorzRuler;
	delete m_pVertRuler;
	delete m_pRulerIntersection;
}

//@mfunc Create the horizontal ruler component.
//@rdesc Pointer to the horizontal ruler component.
//@parm Pointer to an <c IODRuler> conversion interface.
//@comm  This function creates a <c CODRulerComponent> object and then calls
// <mf CODRulerComponent::Create> for the object. The <c IODRuler> pointer
// is required by CODRulerComponent in order to convert measurements to
// logical units. Derived classes can override this function in order to
// create a different type of horizontal ruler.
//@xref <mf CODRulerWrapper_T::GetHorizontalRuler>
template<class base_t>
CODRulerComponent* CODRulerWrapper_T<base_t>::CreateHorizontalRuler(IODRuler* pIRuler)
{
	CODRulerComponent* pRulerComp = new CODRulerComponent(pIRuler);
	pRulerComp->Create(odg_nHorizontalRuler, CRect(0, 0, 0, 0));
	return pRulerComp;
}

//@mfunc Create the vertical ruler component.
//@rdesc Pointer to the vertical ruler component.
//@parm Pointer to an <c IODRuler> conversion interface.
//@comm  This function creates a <c CODRulerComponent> object and then calls
// <mf CODRulerComponent::Create> for the object. The <c IODRuler> pointer
// is required by CODRulerComponent in order to convert measurements to
// logical units. Derived classes can override this function in order to
// create a different type of vertical ruler.
//@xref <mf CODRulerWrapper_T::GetVerticalRuler>
template<class base_t>
CODRulerComponent* CODRulerWrapper_T<base_t>::CreateVerticalRuler(IODRuler* pIRuler)
{
	CODRulerComponent* pRulerComp = new CODRulerComponent(pIRuler);
	pRulerComp->Create(odg_nVerticalRuler, CRect(0, 0, 0, 0));
	return pRulerComp;
}

//@mfunc Create the ruler intersection component.
//@rdesc Pointer to the ruler intersection component.
//@comm  This function creates a <c CODRectComponent> object and then calls
// <mf CODRectComponent::Create> for the object. The fill properties
// for the rectangle are set to solid gray. Derived classes can override
// this function in order to create a different type of ruler intersection
// component.
//@xref <mf CODRulerWrapper_T::GetRulerIntersection>
template<class base_t>
CODComponent* CODRulerWrapper_T<base_t>::CreateRulerIntersection()
{
	CODRectComponent* pRect = new CODRectComponent();
	pRect->Create(0,0,10,10);

	CODFillProperties propFill;
	propFill.SetBkMode(OPAQUE);
	propFill.SetBkColor(RGB(255,255,255));
	propFill.SetColor(RGB(192,192,192));
	propFill.SetStyle(BS_SOLID);
	pRect->AddProperty(propFill);

	return pRect;
}

//@mfunc Return a pointer to the horizontal ruler component.
//@rdesc Pointer to the horizontal ruler component.
//@comm The pointer returned can be used to access the properties
// of the horizontal ruler.
//@xref <mf CODRulerWrapper_T::CreateHorizontalRuler>
template<class base_t>
CODRulerComponent* CODRulerWrapper_T<base_t>::GetHorizontalRuler()
{
	return m_pHorzRuler;
}

//@mfunc Return a pointer to the vertical ruler component.
//@rdesc Pointer to the vertical ruler component.
//@comm The pointer returned can be used to access the properties
// of the vertical ruler.
//@xref <mf CODRulerWrapper_T::CreateVerticalRuler>
template<class base_t>
CODRulerComponent* CODRulerWrapper_T<base_t>::GetVerticalRuler()
{
	return m_pVertRuler;
}

//@mfunc Return a pointer to the ruler intersection component.
//@rdesc Pointer to the ruler intersection component.
//@comm The pointer returned can be used to access the properties
// of the ruler intersection component.
//@xref <mf CODRulerWrapper_T::CreateRulerIntersection>
template<class base_t>
CODComponent* CODRulerWrapper_T<base_t>::GetRulerIntersection()
{
	return m_pRulerIntersection;
}

//@mfunc Set the horizontal and vertical ruler width using a measurement.
//@rdesc void
//@parm Desired ruler width in real-world units.
//@comm This method sets the ruler width measurement. The function
// <mf IODRuler::MeasureToLog> is used to convert the measurement into
// logical units. The width in logical units is then used to set the
// height of the horizontal ruler and the width of the vertical ruler.
//@xref <mf CODRulerWrapper_T::CalculateLogicalUnits>
template<class base_t>
void CODRulerWrapper_T<base_t>::SetRulerWidth(const CODMeasure& mRulerWidth)
{
	m_mRulerWidth = mRulerWidth;

	if (GetRuler() != NULL)
	{
		//
		// Size the ruler components and intersection component.
		//
		CRect rcBounds;
		float fLogRulerWidth;

		CODMeasure mScaleFrom;
		CODMeasure mScaleTo;
		GetRuler()->GetMeasurementScale(mScaleFrom, mScaleTo);
		CODMeasure mScaleFromCvt(mScaleTo.GetUnits(), mScaleFrom);
		CODMeasure mRulerWidthCvt(mScaleTo.GetUnits(), m_mRulerWidth);
		mRulerWidthCvt = mScaleTo * mRulerWidthCvt;
		mRulerWidthCvt = mRulerWidthCvt / mScaleFrom;

		GetRuler()->MeasureToLog(mRulerWidthCvt, fLogRulerWidth);
		CSize szLog((int) fLogRulerWidth, (int) fLogRulerWidth);

		if (m_pHorzRuler != NULL)
		{
			rcBounds = m_pHorzRuler->GetLocalBounds();
			rcBounds.bottom = rcBounds.top + szLog.cy;
			m_pHorzRuler->SetLocalBounds(rcBounds);
			m_pHorzRuler->UpdateRgn();
		}

		if (m_pVertRuler != NULL)
		{
			rcBounds = m_pVertRuler->GetLocalBounds();
			rcBounds.right = rcBounds.left + szLog.cx;
			m_pVertRuler->SetLocalBounds(rcBounds);
			m_pVertRuler->UpdateRgn();
		}

		if (m_pRulerIntersection != NULL)
		{
			rcBounds = m_pRulerIntersection->GetBounds();
			rcBounds.bottom = rcBounds.top + szLog.cy;
			rcBounds.right = rcBounds.left + szLog.cx;
			m_pRulerIntersection->MoveTo(rcBounds);
		}

		// Set the margins of the viewport wrapper to match the
		// size of the rulers
		CODRulerWrapper_T<base_t>::SetMargins(CalcMargins());
	}
}

//@mfunc Turn visibility for a given ruler on or off.
//@rdesc void
//@parm Indicates which ruler (horizontal or vertical) is to be affected.
//@parm TRUE to make the given ruler visible; FALSE to make it invisible.
//@comm This method calls <mf CODComponent::SetVisible> for the specified
// ruler component. It then calls <mf CODRulerWrapper_T::CalcMargins> to
// recalculate the left and top margins of the viewport to reflect the
// change in visibility. The result of CalcMargins is passed to
// MvcWrapper_T::SetMargins.
//@xref <mf CODRulerWrapper_T::CalcMargins>
template<class base_t>
void CODRulerWrapper_T<base_t>::SetRulerVisible(const int nOrientation, const BOOL bVisible)
{
	CODRulerComponent* pRulerComp = NULL;

	if (nOrientation == odg_nHorizontalRuler)
	{
		pRulerComp = m_pHorzRuler;
	}
	else
	{
		pRulerComp = m_pVertRuler;
	}

	if (pRulerComp != NULL)
	{
		pRulerComp->SetVisible(bVisible);
		CODRulerWrapper_T<base_t>::SetMargins(CalcMargins());
	}
}

//@mfunc Sets a flag that indicates whether ruler tracking is enabled or disabled.
//@rdesc void
//@parm Boolean flag that enables or disables ruler tracking.
template<class base_t>
void CODRulerWrapper_T<base_t>::EnableRulerTracking(const BOOL bEnable)
{
	m_bRulerTrackingEnabled = bEnable;

	if (GetCtlr() != NULL)
	{
		if (m_bRulerTrackingEnabled)
		{
			GetCtlr()->AddListener(this);
		}
		else
		{
			GetCtlr()->RemoveListener(this);
		}
	}
}

//@mfunc Set the color used for ruler tracking.
//@rdesc void
//@parm RGB color value.
//@comm This function sets the color that is used for drawing
// tracking lines and rectangles on the rulers.
//@xref <mf CODRulerWrapper_T::RulerTrackPoint>, <mf CODRulerWrapper_T::RulerTrackRect>
template<class base_t>
void CODRulerWrapper_T<base_t>::SetRulerTrackingColor(const COLORREF crCursorTracking)
{
	m_crRulerTracking = crCursorTracking;
}

//@mfunc Draw the rulers to a device context.
//@rdesc void
//@parm Pointer to device context to draw onto.
//@comm This function draws both the horizontal and vertical ruler
// components onto the given device context.
//@xref <mf CODRulerWrapper_T::Draw>, <mf CODRulerWrapper_T::PrepareRulerDC>
template<class base_t>
void CODRulerWrapper_T<base_t>::DrawRulers(CDC* pDC)
{
	if (m_bEraseRulerTrackingPoint)
	{
		MvcViewport::DC dc(this, FALSE);
		RulerTrackPoint(&dc, m_ptLastTrackingPoint);
		m_bEraseRulerTrackingPoint = FALSE;
	}

	if (m_pHorzRuler != NULL)
	{
		PrepareRulerDC(pDC, odg_nHorizontalRuler);
		m_pHorzRuler->Draw(pDC);
	}

	if (m_pVertRuler != NULL)
	{
		PrepareRulerDC(pDC, odg_nVerticalRuler);
		m_pVertRuler->Draw(pDC);
	}
}

//@mfunc Draw the ruler intersection to a device context.
//@rdesc void
//@parm Pointer to device context to draw onto.
//@comm If the horizontal and vertical rulers both exist
// and are visible, this function draws the ruler intersection
// component.
//@xref <mf CODRulerWrapper_T::Draw>, <mf CODRulerWrapper_T::PrepareRulerIntersectionDC>
template<class base_t>
void CODRulerWrapper_T<base_t>::DrawRulerIntersection(CDC* pDC)
{
	if (m_pHorzRuler != NULL && m_pHorzRuler->IsVisible() &&
	    m_pVertRuler != NULL && m_pVertRuler->IsVisible())
	{
		PrepareRulerIntersectionDC(pDC);

		if (m_pRulerIntersection != NULL)
		{
			m_pRulerIntersection->Draw(pDC);
		}
		else
		{
			CBrush brFill(RGB(192,192,192));
			CRect rcIntersect(0,0,m_rcMargins.left, m_rcMargins.top);
			pDC->FillRect(&rcIntersect, &brFill);
			pDC->Rectangle(&rcIntersect);
		}
	}
}

//@mfunc Prepare a device context for either the horizontal or vertical ruler.
//@rdesc void
//@parm Pointer to device context to draw onto.
//@parm Indicates whether to prepare the device context for the horizontal or
// vertical ruler.
//@comm Preparing a DC for drawing the rulers is slightly different than the
// general case of preparing a DC for the viewport. First, the class MvcWrapper_T
// offsets the viewport origin so that the logical point (0,0) starts past the
// margins. The rulers must be drawn within the margins, so this function subtracts
// the margin value back out of the viewport origin so that the rulers can be at
// logical (0,0) and still draw in the margins. Zooming is also a special
// consideration. For the horizontal ruler, the zoom factor should only affect
// the X axis. For the vertical ruler, the zoom factor should only affect the
// Y axis.
//@xref <mf CODRulerWrapper_T::DrawRulers>
template<class base_t>
void CODRulerWrapper_T<base_t>::PrepareRulerDC(CDC* pDC, const int nOrientation)
{
	CSize szWndExt;
	CSize szVpExt;

	// Set the local mapping mode and origins
	pDC->SetMapMode(m_nMapMode);

	CPoint ptLogOrg = GetLogOrigin();
	CPoint ptOrg = GetOrigin();

	if (nOrientation == odg_nHorizontalRuler)
	{
		pDC->SetWindowOrg(ptLogOrg.x, 0);
		pDC->SetViewportOrg(ptOrg.x, ptOrg.y - m_rcMargins.top);
	}
	else
	{
		pDC->SetWindowOrg(0, ptLogOrg.y);
		pDC->SetViewportOrg(ptOrg.x - m_rcMargins.left, ptOrg.y);
	}

	// Combine container extents with local extents
	if (m_nMapMode == MM_ANISOTROPIC || m_nMapMode == MM_ISOTROPIC)
	{
		szWndExt = m_ext.Logical;
		szVpExt = m_ext.Container;
	}
	else
	{
		// Previous extents are preserved when setting MM_ANISOTROPIC. Use
		// the extents set by GDI for this mapping mode.
		pDC->SetMapMode(MM_ANISOTROPIC);
		szWndExt = pDC->GetWindowExt();
		szVpExt = pDC->GetViewportExt();
	}

	// Check to see if Y axis is reversed. This makes positive go
	// up instead of down (i.e. euclidean quadrant I instead of IV).
	// We don't handle this properly at this time, but should
	// sometime in the future. Just flip it back for now.
	if((GetYAxisDirection() == YAXIS_DOWN) || (nOrientation == odg_nHorizontalRuler))
	{
		if (szWndExt.cy < 0 && szVpExt.cy > 0)
		{
			szWndExt.cy *= -1;
			pDC->SetWindowExt(szWndExt);
		}
		else if (szVpExt.cy < 0 && szWndExt.cy > 0)
		{
			szVpExt.cy *= -1;
			pDC->SetViewportExt(szVpExt);
		}
	}

	if (nOrientation == odg_nHorizontalRuler)
	{
		// Scale the logical extents to account for zoom factor
		szWndExt.cx = (long) ((float) szWndExt.cx * m_fScaleWidth);
		szWndExt.cx = (szWndExt.cx == 0L) ? 1L : szWndExt.cx;
	}
	else
	{
		// Scale the logical extents to account for zoom factor
		szWndExt.cy = (long) ((float) szWndExt.cy * m_fScaleHeight);
		szWndExt.cy = (szWndExt.cy == 0L) ? 1L : szWndExt.cy;
	}

	ScaleToDeviceRes(pDC, szVpExt);

	pDC->SetWindowExt(szWndExt);
	pDC->SetViewportExt(szVpExt);

	// Calculate and exclude from drawing region right and bottom margins.
#ifndef OV_HIGH_RES
	CRect rcMargins, rcExl;
	GetMargins( rcMargins );

	LONG xBorder = GetBounds().right;
	LONG yBorder = GetBounds().bottom;

	pDC->SelectClipRgn( NULL );

	rcExl.SetRect( xBorder, 0, xBorder + rcMargins.right, yBorder + rcMargins.bottom );
	pDC->DPtoLP( rcExl );
	rcExl.NormalizeRect();
	pDC->ExcludeClipRect( rcExl );

	rcExl.SetRect( 0, yBorder, xBorder + rcMargins.right, yBorder + rcMargins.bottom );
	pDC->DPtoLP( rcExl );
	rcExl.NormalizeRect();
	pDC->ExcludeClipRect( rcExl );
#endif
}

//@mfunc Prepare a device context to draw the ruler intersection component.
//@rdesc void
//@parm Pointer to device context to draw onto.
// vertical ruler.
//@comm As with the ruler components, preparing a DC for drawing the ruler
// intersection component requires some special consideration. The margin
// values are subtracted from the viewport origin so that the ruler
// intersection component may be drawn at logical point (0,0). Subtracting
// the margin values from the viewport origin allows drawing to take
// place in the margin. This function does not adjust the window extents
// for zooming, because the size of the ruler intersection is constant
// regardless of the zoom factor.
//@xref <mf CODRulerWrapper_T::DrawRulerIntersection>
template<class base_t>
void CODRulerWrapper_T<base_t>::PrepareRulerIntersectionDC(CDC* pDC)
{
	CSize szWndExt;
	CSize szVpExt;

	// Set the local mapping mode and origins
	pDC->SetMapMode(m_nMapMode);

	CPoint ptLogOrg = GetLogOrigin();
	CPoint ptOrg = GetOrigin();

	pDC->SetWindowOrg(0, 0);
	pDC->SetViewportOrg(ptOrg.x - m_rcMargins.left, ptOrg.y - m_rcMargins.top);

	// Combine container extents with local extents
	if (m_nMapMode == MM_ANISOTROPIC || m_nMapMode == MM_ISOTROPIC)
	{
		szWndExt = m_ext.Logical;
		szVpExt = m_ext.Container;
	}
	else
	{
		// Previous extents are preserved when setting MM_ANISOTROPIC. Use
		// the extents set by GDI for this mapping mode.
		pDC->SetMapMode(MM_ANISOTROPIC);
		szWndExt = pDC->GetWindowExt();
		szVpExt = pDC->GetViewportExt();
	}

	// Check to see if Y axis is reversed. This makes positive go
	// up instead of down (i.e. euclidean quadrant I instead of IV).
	// We don't handle this properly at this time, but should
	// sometime in the future. Just flip it back for now.
	if (szWndExt.cy < 0 && szVpExt.cy > 0)
	{
		szWndExt.cy *= -1;
		pDC->SetWindowExt(szWndExt);
	}
	else if (szVpExt.cy < 0 && szWndExt.cy > 0)
	{
		szVpExt.cy *= -1;
		pDC->SetViewportExt(szVpExt);
	}

	ScaleToDeviceRes(pDC, szVpExt);

	pDC->SetWindowExt(szWndExt);
	pDC->SetViewportExt(szVpExt);
}

//@mfunc Calculate the margins based on the ruler width.
//@rdesc Rectangle containing the margins.
//@comm This function calculates the margins required to accomodate the
// horizontal and vertical rulers. The ruler width is converted from a
// measurement into logical units using <mf IODRuler::MeasureToLog>. Then,
// the logical width is converted into device units using LPtoDP. The
// rectangle returned specifies the margins in device units.
//@xref <mf CODRulerWrapper_T::SetRulerWidth>
template<class base_t>
CRect CODRulerWrapper_T<base_t>::CalcMargins()
{
	CRect rcMargins(0,0,0,0);

	CWnd* pWnd = GetWnd();
	if (pWnd != NULL && IsWindow(pWnd->m_hWnd))
	{
		CSize szRulerPels(0,0);

		if (m_pHorzRuler != NULL && m_pHorzRuler->IsVisible())
			szRulerPels.cy = m_pHorzRuler->GetSize().cy;
		if (m_pVertRuler != NULL && m_pVertRuler->IsVisible())
			szRulerPels.cx = m_pVertRuler->GetSize().cx;

		LPtoDP(&szRulerPels);

		rcMargins.top = szRulerPels.cy;
		rcMargins.left = szRulerPels.cx;
	}

	return rcMargins;
}

//@mfunc Draw projection of a given point in the viewport onto the rulers.
//@rdesc void
//@parm Pointer to device context to draw onto.
//@parm Point in the viewport specified in device units.
//@comm The X coordinate of the given point is drawn as a line on the
// horizontal ruler. The Y coordinate of the given point is drawn as a
// line on the vertical ruler. The lines are XOR'd onto the DC so that
// calling this function a second time erases the line.
//@xref <mf CODRulerWrapper_T::SetRulerTrackingColor>
template<class base_t>
void CODRulerWrapper_T<base_t>::RulerTrackPoint(CDC* pDC, const CPoint& pt)
{
	CPen penMark(PS_SOLID, 0, m_crRulerTracking);
	CPen* pPrevPen = (CPen*) pDC->SelectObject(&penMark);
	int nPrevRop2 = pDC->SetROP2(R2_NOTXORPEN);

	if (m_pHorzRuler != NULL && m_pHorzRuler->IsVisible())
	{
		PrepareRulerDC(pDC, odg_nHorizontalRuler);
		CRect rcHorzRulerBounds(m_pHorzRuler->GetBounds());
		pDC->MoveTo(pt.x, rcHorzRulerBounds.top);
		pDC->LineTo(pt.x, rcHorzRulerBounds.bottom);
	}

	if (m_pVertRuler != NULL && m_pVertRuler->IsVisible())
	{
		PrepareRulerDC(pDC, odg_nVerticalRuler);
		CRect rcVertRulerBounds(m_pVertRuler->GetBounds());
		pDC->MoveTo(rcVertRulerBounds.left, pt.y);
		pDC->LineTo(rcVertRulerBounds.right, pt.y);
	}

	pDC->SetROP2(nPrevRop2);
	pDC->SelectObject(pPrevPen);
}

//@mfunc Draw projection of a given rectangle in the viewport onto the rulers.
//@rdesc void
//@parm Pointer to device context to draw onto.
//@parm Rectangle in viewport specified in device units.
template<class base_t>
void CODRulerWrapper_T<base_t>::RulerTrackRect(CDC* pDC, const CRect& rect)
{
	CPen penMark(PS_SOLID, 1, m_crRulerTracking);
	CPen* pPrevPen = (CPen*) pDC->SelectObject(&penMark);
	CBrush brMark(m_crRulerTracking);
	pDC->SelectObject(&brMark);
	int nPrevRop2 = pDC->SetROP2(R2_NOTXORPEN);

	if (m_pHorzRuler != NULL && m_pHorzRuler->IsVisible())
	{
		PrepareRulerDC(pDC, odg_nHorizontalRuler);

		CRect rcMarker(m_pHorzRuler->GetBounds());
		rcMarker.left = rect.left;
		rcMarker.right = rect.right;
		pDC->Rectangle(&rcMarker);
	}

	if (m_pVertRuler != NULL && m_pVertRuler->IsVisible())
	{
		PrepareRulerDC(pDC, odg_nVerticalRuler);

		CRect rcMarker(m_pVertRuler->GetBounds());
		rcMarker.top = rect.top;
		rcMarker.bottom = rect.bottom;
		pDC->Rectangle(&rcMarker);
	}

	pDC->SetROP2(nPrevRop2);
	pDC->SelectObject(pPrevPen);
}

//@mfunc Creates the viewport and optional controller.
//@rdesc TRUE if creation of viewport successful; otherwise FALSE.
//@comm Creates the horizontal ruler, vertical ruler, and 
// ruler intersection
// Calls the base class Create. If base class Create is
// successful, the viewport is added to the controller as an event listener
// so that this class can respond to mouse move events by
// tracking the mouse on the rulers.
template<class base_t>
BOOL CODRulerWrapper_T<base_t>::Create(CWnd* pWnd, sfl::MvcVisualPart* pContainer)
{
	ASSERT(m_pHorzRuler == NULL);
	ASSERT(m_pVertRuler == NULL);
	ASSERT(m_pRulerIntersection == NULL);

	m_pHorzRuler			= CreateHorizontalRuler(GetRuler());
	m_pVertRuler			= CreateVerticalRuler(GetRuler());
	m_pRulerIntersection	= CreateRulerIntersection();

	// rulers and their intersection must be created before creating
	// the base class. otherwise the ruler widths will not be set.
	BOOL bCreate = MvcWrapper_T<base_t>::Create(pWnd, pContainer);

	// check all creations succeeded before adding this viewport
	// as a event listener
	if(bCreate && 
	   m_pHorzRuler != NULL && 
	   m_pVertRuler != NULL && 
	   m_pRulerIntersection != NULL)
	{
		if(GetCtlr() != NULL && m_bRulerTrackingEnabled)
		{
			GetCtlr()->AddListener(this);
		}
	}
	else
	{
		// deallocate resources if any creation steps fail and indicate failure
		bCreate = FALSE; 

		delete m_pHorzRuler;
		m_pHorzRuler = NULL;

		delete m_pVertRuler;
		m_pVertRuler = NULL;

		delete m_pRulerIntersection;
		m_pRulerIntersection = NULL;
	}

	return bCreate;
}

//@mfunc Convert any real-world measurements, such as points,
// to logical units using the given device context.
//@rdesc void
//@parm Pointer to device context to use for conversions.
//@comm This class overrides the base class implementation of this function
// in order to update the logical dimensions of the ruler components. This
// done by calling <mf CODRulerWrapper_T::SetRulerWidth> with the current ruler
// width.
//@xref <mf CODViewport::CalculateLogicalUnits>, <mf CODRulerWrapper_T::SetRulerWidth>
template<class base_t>
void CODRulerWrapper_T<base_t>::CalculateLogicalUnits(CDC* pDC)
{
	base_t::CalculateLogicalUnits(pDC);

	//
	// Force logical size of ruler components to be recalculated
	// based on the current ruler width.
	//
	SetRulerWidth(m_mRulerWidth);

	if (m_pHorzRuler != NULL)
	{
		m_pHorzRuler->CalculateLogicalUnits(pDC);
		m_pHorzRuler->UpdateRgn();
	}

	if (m_pVertRuler != NULL)
	{
		m_pVertRuler->CalculateLogicalUnits(pDC);
		m_pVertRuler->UpdateRgn();
	}
}

template<class base_t>
void CODRulerWrapper_T<base_t>::SetVirtualOrigin(int x,int y)
{
	MvcWrapper_T<base_t>::SetVirtualOrigin(x,y);

	//
	// Update the origin of the rulers.
	//
	if (m_pHorzRuler != NULL)
	{
		CRect rcHorzBounds(m_pHorzRuler->GetLocalBounds());
		rcHorzBounds.NormalizeRect();
		rcHorzBounds.left = x;
		m_pHorzRuler->SetLocalBounds(rcHorzBounds);
		m_pHorzRuler->UpdateRgn();
	}

	if (m_pVertRuler != NULL)
	{
		CRect rcVertBounds(m_pVertRuler->GetLocalBounds());
		rcVertBounds.NormalizeRect();
		rcVertBounds.top = y;
		m_pVertRuler->SetLocalBounds(rcVertBounds);
		m_pVertRuler->UpdateRgn();
	}
}

//@mfunc Set the virtual size of the viewport in logical units.
//@syntax SetVirtualSize(int cx, int cy)
//@syntax SetVirtualSize(const CSize& szVirtual)
//@rdesc void
//@parm int | cx | The virtual width in logical units
//@parm int | cy | The virtual height in logical units
//@parm const CSize& | szVirtual | The new virtual size
//@comm This class overrides the base class implementation of this
// function in order to resize the ruler components. The width
// of the horizontal ruler component and the height of the
// vertical ruler component match the virtual size of the
// viewport.
template<class base_t>
void CODRulerWrapper_T<base_t>::SetVirtualSize(int cx,int cy)
{
	MvcWrapper_T<base_t>::SetVirtualSize(cx,cy);

	//
	// Update the length of the rulers.
	//

	CSize szLog = GetLogSize();

	cx = _ODMAX((LONG) cx, szLog.cx);
	cy = _ODMAX((LONG) cy, szLog.cy);

	if (m_pHorzRuler != NULL)
	{
		CRect rcHorzBounds(m_pHorzRuler->GetLocalBounds());
		rcHorzBounds.NormalizeRect();
		rcHorzBounds.right = rcHorzBounds.left + cx;
		m_pHorzRuler->SetLocalBounds(rcHorzBounds);
		m_pHorzRuler->UpdateRgn();
	}

	if (m_pVertRuler != NULL)
	{
		CRect rcVertBounds(m_pVertRuler->GetLocalBounds());
		rcVertBounds.NormalizeRect();
		rcVertBounds.bottom = rcVertBounds.top + cy;
		m_pVertRuler->SetLocalBounds(rcVertBounds);
		m_pVertRuler->UpdateRgn();
	}
}

//@mfunc Set the width and height of the viewport in the device units.
//@syntax CSize SetSize(int cx, int cy)
//@syntax CSize SetSize(const CSize& sz)
//@rdesc Previous size of viewport.
//@parm int | cx | The width in device units
//@parm int | cy | The height in device units
//@parm const CSize& | sz | The new viewport size
//@comm This class overrides the base class implementation of this
// function in order to resize the ruler components. The width
// of the horizontal ruler component and the height of the
// vertical ruler component match the virtual size of the
// viewport.
template<class base_t>
CSize CODRulerWrapper_T<base_t>::SetSize(int cx, int cy)
{
	CSize szPrev = MvcWrapper_T<base_t>::SetSize(cx,cy);

	CWnd* pWnd = GetWnd();
	if (pWnd != NULL && IsWindow(pWnd->m_hWnd))
	{
		CSize szLog(cx,cy);
		DPtoLP(&szLog);
		CSize szVirtual(GetVirtualSize());
		CSize szRuler;

		szRuler.cx = _ODMAX(szVirtual.cx, szLog.cx);
		szRuler.cy = _ODMAX(szVirtual.cy, szLog.cy);

		if (m_pHorzRuler != NULL)
		{
			CRect rcHorzBounds(m_pHorzRuler->GetLocalBounds());
			rcHorzBounds.right = rcHorzBounds.left + szRuler.cx;
			m_pHorzRuler->SetLocalBounds(rcHorzBounds);
			m_pHorzRuler->UpdateRgn();
		}

		if (m_pVertRuler != NULL)
		{
			CRect rcVertBounds(m_pVertRuler->GetLocalBounds());
			rcVertBounds.bottom = szRuler.cy;
			m_pVertRuler->SetLocalBounds(rcVertBounds);
			m_pVertRuler->UpdateRgn();
		}
	}

	return szPrev;
}

//@mfunc Invalidate the specified visual component.
//@rdesc void
//@parm MvcVisualComponent* | pVC | A pointer to a component to invalidate
//@parmopt BOOL | bErase | TRUE | Should the visual part be completely erased prior to redraw
//@parmopt BOOL | bRepairNow | FALSE | Repair the invalid area immediately
//@comm This class overrides the base class implementation of this function in order to
// erase any tracking remnants on the rulers. It then calls the base class implementation.
//@xref <mf CODRulerWrapper_T::RulerTrackPoint>
template<class base_t>
void CODRulerWrapper_T<base_t>::InvalidateVisual(sfl::IVisual* pVisual, BOOL bErase, BOOL bRepairNow)
{
	CRect rcLog;

	if (m_bEraseRulerTrackingPoint)
	{
		MvcViewport::DC dc(this, FALSE);
		RulerTrackPoint(&dc, m_ptLastTrackingPoint);
		m_bEraseRulerTrackingPoint = FALSE;
	}

	if (pVisual == this)
	{
		CRect rcMargins;
		GetMargins(rcMargins);
		rcLog = GetBounds();

#ifdef OV_HIGH_RES
		rcLog.InflateRect(&rcMargins);
#else
		// Right and bottom margins are not invalidated.
		//rcLog.InflateRect(&rcMargins);
		rcLog.InflateRect( CRect( rcMargins.left, rcMargins.top, 0, 0 ) );
#endif
		DPtoLP(&rcLog);

	}
	else
	{
		sfl::IBounds2D* pIBounds = guid_cast<sfl::IBounds2D*>(pVisual);
		if (pIBounds != NULL)
		{
			rcLog = pIBounds->GetBounds();
		}
	}

	InvalidateRect(rcLog, bErase, bRepairNow);
}

//@mfunc Invalidates the specified rectangle of this viewport in logical coordinates.
//@rdesc void
//@parm const CRect& | rcLog | Specifies the rectangle to invalidate, in logical coordinates
//@parmopt BOOL | bErase | TRUE | Should the visual part be completely erased prior to redraw
//@parmopt BOOL | bRepairNow | FALSE | Repair the invalid area immediately
//@comm This class overrides the base class implementation of this function in order to
// erase any tracking remnants on the rulers. It then calls the base class implementation.
//@xref <mf CODRulerWrapper_T::RulerTrackPoint>
template<class base_t>
void CODRulerWrapper_T<base_t>::InvalidateRect(const CRect& rcLog, BOOL bErase, BOOL bRepairNow)
{
	if (m_bEraseRulerTrackingPoint)
	{
		MvcViewport::DC dc(this, FALSE);
		RulerTrackPoint(&dc, m_ptLastTrackingPoint);
		m_bEraseRulerTrackingPoint = FALSE;
	}

	base_t::InvalidateRect(rcLog, bErase, bRepairNow);
}

//@mfunc Draw the viewport and rulers to a device context.
//@rdesc void
//@parm Device context to draw into.
//@comm Calls the base class Draw method and then draws the horizontal
// ruler, vertical ruler, and ruler intersection component.
//@xref <mf CODRulerWrapper_T::DrawRulers>, <mf CODRulerWrapper_T::DrawRulerIntersection>
template<class base_t>
void CODRulerWrapper_T<base_t>::Draw(CDC* pDC)
{
	MvcWrapper_T<base_t>::Draw(pDC);
	DrawRulers(pDC);
	DrawRulerIntersection(pDC);
}

//@mfunc Erases the viewport contents.
//@rdesc void
//@parm CDC* | pDC | The dc to draw onto.
//@comm Erases tracking in the viewport.
template<class base_t>
void CODRulerWrapper_T<base_t>::Erase(CDC* pDC)
{
	pDC;

	if (m_bRulerTrackingEnabled)
	{
		MvcViewport::DC dc(this, FALSE);

		if (m_bEraseRulerTrackingPoint)
		{
			RulerTrackPoint(&dc, m_ptLastTrackingPoint);
			m_bEraseRulerTrackingPoint = FALSE;
		}

		if (m_bEraseRulerTrackingRect)
		{
			RulerTrackRect(&dc, m_rcLastTrackingRect);
			m_bEraseRulerTrackingRect = FALSE;
		}
	}
}

//@mfunc Handle mouse move events.
//@rdesc TRUE if event is handled; otherwise FALSE.
//@parm Flags indicating if certain virtual keys were pressed when
// the mouse event occurred.
//@parm Point at which the mouse event occurred.
template<class base_t>
bool CODRulerWrapper_T<base_t>::OnMouseMove(UINT nFlags, POINT pt)
{
	nFlags;
	ASSERT(m_bRulerTrackingEnabled);

	MvcViewport::DC dc(this, TRUE);

	CPoint ptMove(pt);
	dc.DPtoLP(&ptMove);

	if (m_bEraseRulerTrackingPoint)
	{
		RulerTrackPoint(&dc, m_ptLastTrackingPoint);
	}

	RulerTrackPoint(&dc, ptMove);
	m_bEraseRulerTrackingPoint = TRUE;
	m_ptLastTrackingPoint = ptMove;

	return FALSE;
}

//@mfunc Draws the tracking for components that are being moved.
//@rdesc Always returns TRUE.
//@parm A pointer to the tracking object for the set of components.
//@parm Horizontal distance of movement in logical units
//@parm Vertical distance of movement in logical units
template<class base_t>
BOOL CODRulerWrapper_T<base_t>::TrackMovement(CODComponentSetTracker* pSetTracker, int nOffsetX, int nOffsetY)
{
	BOOL bSuccess = base_t::TrackMovement(pSetTracker, nOffsetX, nOffsetY);

	if (m_bRulerTrackingEnabled)
	{
		MvcViewport::DC dc(this, FALSE);
		CRect rcTrack = pSetTracker->GetUpdateRect();

		if (m_bEraseRulerTrackingPoint)
		{
			RulerTrackPoint(&dc, m_ptLastTrackingPoint);
			m_bEraseRulerTrackingPoint = FALSE;
		}

		RulerTrackRect(&dc, rcTrack);
		m_rcLastTrackingRect = rcTrack;
		m_bEraseRulerTrackingRect = TRUE;
	}

	return bSuccess;
}

//@mfunc Draws the tracking for components that are being scaled.
//@rdesc void
//@parm A pointer to the tracking object for the set of components.
//@parm Horizontal scaling factor.
//@parm Vertical scaling factor.
//@parm The control point to use as the origin for the scale operation.
template<class base_t>
void CODRulerWrapper_T<base_t>::TrackScaling(CODComponentSetTracker* pSetTracker, float fScaleX, float fScaleY, OD_CONTROL_POINT nControlPoint)
{
	base_t::TrackScaling(pSetTracker, fScaleX, fScaleY, nControlPoint);

	if (m_bRulerTrackingEnabled)
	{
		MvcViewport::DC dc(this, FALSE);
		CRect rcTrack = pSetTracker->GetUpdateRect();

		if (m_bEraseRulerTrackingPoint)
		{
			RulerTrackPoint(&dc, m_ptLastTrackingPoint);
			m_bEraseRulerTrackingPoint = FALSE;
		}

		RulerTrackRect(&dc, rcTrack);
		m_rcLastTrackingRect = rcTrack;
		m_bEraseRulerTrackingRect = TRUE;
	}
}

//@mfunc Draws the tracking for components as their vertices are moved.
//@rdesc void
//@parm A pointer to the tracking object for the set of components.
//@parm Index of the vertex in array of vertices.
//@parm X-offset of tracked vertex from original position.
//@parm Y-offset of tracked vertex from original position.
template<class base_t>
OD_MOVEVERTEX_RC CODRulerWrapper_T<base_t>::TrackMovingVertex(CODComponentSetTracker* pSetTracker, int nVertexIndex, int nOffsetX, int nOffsetY)
{
	OD_MOVEVERTEX_RC rc = base_t::TrackMovingVertex(pSetTracker, nVertexIndex, nOffsetX, nOffsetY);

	if (m_bRulerTrackingEnabled)
	{
		MvcViewport::DC dc(this, FALSE);

		if (m_bEraseRulerTrackingPoint)
		{
			RulerTrackPoint(&dc, m_ptLastTrackingPoint);
			m_bEraseRulerTrackingPoint = FALSE;
		}
	}

	return rc;
}

//@mfunc Erases the tracking for a set of tracking objects.
//@rdesc void
//@parm Set of tracking objects.
template<class base_t>
void CODRulerWrapper_T<base_t>::EraseTracking(CODComponentSetTracker* pSetTracker)
{
	if (m_bRulerTrackingEnabled)
	{
		if (m_bEraseRulerTrackingRect)
		{
			MvcViewport::DC dc(this, FALSE);
			RulerTrackRect(&dc, m_rcLastTrackingRect);
			m_bEraseRulerTrackingRect = FALSE;
		}
	}

	base_t::EraseTracking(pSetTracker);
}

//@type CODRulerViewport | This typedef instantiates the CODRulerWrapper_T template with
// the class CODViewport. It decorates a canvas viewport with horizontal and vertical
// rulers using the <c CODRulerWrapper_T> template.
typedef CODRulerWrapper_T<CODViewport> CODRulerViewport;

//@type CODBufferedRulerViewport | This typedef instantiates the MvcBufferedWrapper_T template with
// CODRulerViewport. It adds back buffering to a <c CODRulerViewport> using the
// MvcBufferedWrapper_T template.
typedef sfl::MvcBufferedWrapper_T<CODRulerViewport> CODBufferedRulerViewport;

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif  // __ODRULERWRAPPER_H__

