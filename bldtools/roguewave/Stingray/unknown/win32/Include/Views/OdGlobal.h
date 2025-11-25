/////////////////////////////////////////////////////////////////////////////
//@doc CODGlobal
//@module OdGlobal.h | Global constants and methods.
//
// Objective Views<tm>
// <nl>Copyright (C) 1999, 2002 Rogue Wave Software Inc.               
//
// This source code is only intended as a supplement to the Objective 
// Views User's Guide and related electronic documentation provided with 
// the library. See these sources for detailed information regarding the 
// Objective Views product.
//
// Author: William Loeb
// <nl>Created: 11/97
//
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODGLOBAL_H__
#define __ODGLOBAL_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include "Foundation\CppIface.h"

// Macro to shorten runtime type information calls
#define ISA(pObj, className) pObj->IsKindOf(RUNTIME_CLASS(className))

// Macros to load and store class schema ID in archives
#define PUT_SCHEMA(ar, className) \
	(ar << (UINT) ((RUNTIME_CLASS(className)->m_wSchema) & ~VERSIONABLE_SCHEMA))

#define GET_SCHEMA(ar, nSchema) ar >> nSchema

// Used to signify an invalid value.
#define OD_UNDEFINED -1

//@type IODObject | Interface for supporting reference counting and interface
// interrogation. IUnknown defines this functionality, so IODObject is just an
// alias for IUnknown. IUnknown is not used directly to avoid giving the
// impression that the library provides full COM support.

class IODObject : public sfl::IQueryGuid, public sfl::IRefCount
{
};

/////////////////////////////////////////////////////////////////////////////
// Math constants

//@const Pi constant used for mathematical computations.
const float odg_fPi = 3.14159f;
//@const Number of radians per degree.
const float odg_fRadiansPerDegree = odg_fPi/180.0f;
//@const Number of degrees per radian.
const float odg_fDegreesPerRadian = 180.0f/odg_fPi;

/////////////////////////////////////////////////////////////////////////////
// Define _ODMIN and _ODMAX to avoid conflicts with other libraries.

#if (_MSC_VER >= 1100)

template<class _Type> inline
	const _Type& _ODMIN(const _Type& _X, const _Type& _Y)
	{return (_Y < _X ? _Y : _X); }

template<class _Type> inline
	const _Type& _ODMAX(const _Type& _X, const _Type& _Y)
	{return (_X < _Y ? _Y : _X); }

#else

#define _ODMIN(a,b)  (((a) < (b)) ? (a) : (b))
#define _ODMAX(a,b)  (((a) > (b)) ? (a) : (b))

#endif

/////////////////////////////////////////////////////////////////////////////
// Grid defaults

//@const Default horizontal grid spacing: 1/8 inch
const float odg_fDefaultGridSpacingX = 0.125f;
//@const Default vertical grid spacing: 1/8 inch
const float odg_fDefaultGridSpacingY = 0.125f;
//@const Default grid color: Black
const COLORREF odg_crDefaultGridColor = RGB(0,0,0);
//@const Default background color: Gray
const COLORREF odg_crDefaultBkgndColor = RGB(255,255,255);
//@const Default diagram size: 1000 x 1000
const SIZE odg_sizeDefaultCanvasSize = {1000,1000};
//@const Default aspect ratio: 1:1
const SIZE odg_sizeDefaultAspectRatio = {1,1};

/////////////////////////////////////////////////////////////////////////////
// Handle defaults

//@const Default horizontal control handle size: 3 x 3
const SIZE odg_sizeDefaultHandleSize = {3,3};

/////////////////////////////////////////////////////////////////////////////
// Zoom defaults

//@const Default zoom minimum: 5%
const int odg_nDefaultZoomMin = 5;
//@const Default zoom maximum: %1500
const int odg_nDefaultZoomMax = 1500;
//@const Default zoom increment
const int odg_nDefaultZoomIncrement = 25;

/////////////////////////////////////////////////////////////////////////////
// Enumerations

//@enum OD_CONTROL_POINT | One of the standard points forming a box
// around a component. These are used for geometric reference.
enum OD_CONTROL_POINT
{
	OD_TOP_LEFT,		//@emem Top left corner
	OD_TOP_CENTER,		//@emem Center of the top edge
	OD_TOP_RIGHT,		//@emem Top right corner
	OD_CENTER_RIGHT,	//@emem Center of the right edge
	OD_BOTTOM_RIGHT,	//@emem Bottom right corner
	OD_BOTTOM_CENTER,	//@emem Center of the bottom edge
	OD_BOTTOM_LEFT,		//@emem Bottom left corner
	OD_CENTER_LEFT,		//@emem Center of the left edge
	OD_CENTER			//@emem Center
};

//@enum OD_ORDER | Different ways to change the order of components.
// The order determines the layering of the components -- the order
// in which they are drawn. The components int the front of the order
// are drawn on top of those in the back of the order.
enum OD_ORDER
{
	OD_ORDER_FRONT,		//@emem Bring to the front of the order
	OD_ORDER_BACK,		//@emem Send to back of the order
	OD_ORDER_FORWARD,	//@emem Bring forward one in the order
	OD_ORDER_BACKWARD	//@emem Move backward one in the order
};

//@enum OD_ALIGNMENT | The possible ways to align components with
// each other.
enum OD_ALIGNMENT
{
	OD_ALIGN_TOP,		//@emem Align the tops of components.
	OD_ALIGN_MIDDLE,	//@emem Align the middles of components.
	OD_ALIGN_BOTTOM,	//@emem Align the bottoms of components.
	OD_ALIGN_LEFT,		//@emem Align the left sides of components.
	OD_ALIGN_CENTER,	//@emem Align the centers of components.
	OD_ALIGN_RIGHT,		//@emem Align the right sides of components.
};

//@enum OD_SELECTION_MODE | Viewport rubber-band selection behavior.
enum OD_SELECTION_MODE
{
	OD_SEL_CONTAINED,    //@emem Select components contained by selection rectangle.
	OD_SEL_INTERSECTING, //@emem Select components whose rectangles are intersected by the selection rectangle.
};

//@enum OD_MOVEVERTEX_RC | Return codes for CODPointComponent::MoveVertex() and CODViewport::TrackMovingVertex().
enum OD_MOVEVERTEX_RC
{
	OD_MVRC_SUCCESSFUL,   //@emem Move vertex operation successful.
	OD_MVRC_XMOVEINVALID, //@emem Invalid move in the X direction.
	OD_MVRC_YMOVEINVALID, //@emem Invalid move in the Y direction.
	OD_MVRC_MOVEINVALID,  //@emem Invalid move in the X and Y directions.
};

/////////////////////////////////////////////////////////////////////////////
// CODGlobal
//
//@doc CODGlobal
//@class Global methods for use by all classes. These are all static.
class CODGlobal
{
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODGlobal();
	//@cmember
	/* Destructor. */
	virtual ~CODGlobal();

#ifdef _DEBUG
// Debug drawing
public:
   //@cmember
	/* Debug drawing mode flag; if enabled, the viewport draws the */
   //       component region and vertices in addition to the component itself.
	static BOOL m_bDebugDraw;

   //@cmember
	/* Gets the debug drawing mode; if enabled, the viewport draws the */
   //       component region and vertices in addition to the component itself.
	static BOOL GetDebugDraw();

   //@cmember
	/* Sets the debug drawing mode; if enabled, the viewport draws the */
   //       component region and vertices in addition to the component itself.
	static void SetDebugDraw(BOOL bDebugDraw);
#endif // _DEBUG

// General operations
public:
	//@cmember
	/* Docks a control bar to the left of another control bar. */
	static void DockControlBarLeftOf(CFrameWnd* pFrameWnd, CControlBar* pBar, CControlBar* pLeftOf);
	//@cmember
	/* Shows the last error message produced by resource access functions. */
	static void ShowLastError(LPCTSTR lpszCaption);
	//@cmember
	/* Determines if positive Y-Axis for the device context is up or down. */
	static bool IsYAxisUp(const CDC& dc);

// Math Operations
public:
	//@cmember
	/* Calculates the angle between two points. The result is in tenths of a degree.*/
	static int Angle(const CPoint pt0, const CPoint pt1);
	//@cmember
	/* Calculates the distance between two points. */
	static int PointDistance(const CPoint pt0, const CPoint pt1);
	//@cmember
	/* Finds the point on a line that is closest to another point. */
	static CPoint ClosestPointOnLine(const CPoint pt0, const CPoint pt1, const CPoint ptFind);
	//@cmember
	/* Determines if two lines intersect. */
	static BOOL Intersect(POINT pt0, POINT pt1, POINT pt2, POINT pt3);
	//@cmember
	/* Determines if two lines intersect, and if so, the intersection point. */
	static BOOL IntersectionPt(POINT pt0, POINT pt1, POINT pt2, POINT pt3,
							   LPPOINT lpptIntersection);
	//@cmember
	/* Determines if moving between three points you are travelling
	   in a counter clockwise direction. */
	static int CCW(POINT pt0, POINT pt1, POINT pt2);
	//@cmember
	/* Calculates the direction of a point relative to the center of a rectangle. */
	static CSize CalcOrthogonalDirection(const CPoint& ptEndPt, const CRect& rcBounds);

	//@cmember
	/* Rounds a floating point number to an integer. */
	static int Round(float fRound);

// Rectangle Operations
public:
	//@cmember
	/* Determines if a point is within a rectangle. */
	static BOOL PtInRect(CPoint point, CRect rect);
	//@cmember
	/* Determines if two rectangles intersect. */
	static BOOL RectIntersect(CRect rect1, CRect rect2);
	//@cmember
	/* Determines if one rectangle is inside another. */
	static BOOL RectWithin(CRect rcSmall, CRect rcLarge);
	//@cmember
	/* Normalizes CRect so that both the height and width are positive. */
	static void NormalizeRect(CRect& rect);
	//@cmember
	/* Combines two rectangles into one. */
	static CRect UnionRect(CRect rect1, CRect rect2);
	//@cmember
	/* Creates a rectangle which includes the points passed in. */
	static CRect MakeBoundingRect(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Get one of the rectangles's 9 standard control points. */
	static void GetControlPoint(const CRect& rcBounds, OD_CONTROL_POINT nControlPoint, float& fControlX, float& fControlY);
	//@cmember
	/* Get one of the rectangles's 9 standard control points. */
	static CPoint GetControlPoint(const CRect& rcBounds, OD_CONTROL_POINT nControlPoint);

// Font Operations
public:
	//@cmember
	/* Converts a point size to a logical size. */
	static int PointsToLogical(const int nPoints, CDC* pDC = NULL, BOOL bVertical = TRUE);
	//@cmember
	/* Converts a logical size to a point size. */
	static int LogicalToPoints(const int nLog, CDC* pDC = NULL, BOOL bVertical = TRUE);

// Scaling Operations
public:
	//@cmember
	/* Takes a set of scaling information and calculates what control point
	   to use in order to inverse that scaling. */
	static OD_CONTROL_POINT GetInverseScalingPoint(float fScaleX, float fScaleY, OD_CONTROL_POINT nControl);
};

/////////////////////////////////////////////////////////////////////////////
// CODGlobal inline methods

//@mfunc Rounds a floating point number to an integer.
//@rdesc The rounded number.
//@parm The number to be rounded.
inline int CODGlobal::Round(float fRound)
{
	int nRound = (int)fabs(fRound);
	nRound = (fabs(fRound) - (float)nRound >= 0.5) ? nRound+1 : nRound;
	return (fRound < 0) ? -nRound : nRound;
}

//@mfunc Normalizes CRect so that both the height and width are positive.
//@rdesc void
//@parm Rectangle to be normalized.
inline void CODGlobal::NormalizeRect(CRect& rect)
{
	// CRect::NormalizeRect is not inline so don't call it
	// if we don't have to.
	if ((rect.left > rect.right) || (rect.top > rect.bottom))
		rect.NormalizeRect();
}

//@mfunc Creates a rectangle equal to the union of the two source rectangles. 
// The union is the smallest rectangle that contains both source rectangles. 
//@rdesc The union of the two rectangles.
//@parm The first rectangle to combine.
//@parm The second rectangle to combine.
//@comm The MFC method CRect::UnionRect ignores source rectangles which have
// a zero width or height.  This version will still use those values.
inline CRect CODGlobal::UnionRect(CRect rect1, CRect rect2)
{
	CRect rcUnion;

	CODGlobal::NormalizeRect(rect1);
	CODGlobal::NormalizeRect(rect2);

	if (rect1.top    == 0 &&
		rect1.left   == 0 &&
		rect1.bottom == 0 &&
		rect1.right  == 0)
	{
		return rect2;
	}

	if (rect2.top    == 0 &&
		rect2.left   == 0 &&
		rect2.bottom == 0 &&
		rect2.right  == 0)
	{
		return rect1;
	}

	rcUnion.left   = _ODMIN(rect1.left,   rect2.left);
	rcUnion.top    = _ODMIN(rect1.top,    rect2.top);
	rcUnion.right  = _ODMAX(rect1.right,  rect2.right);
	rcUnion.bottom = _ODMAX(rect1.bottom, rect2.bottom);

	return rcUnion;
}


/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODGLOBAL_H__

/////////////////////////////////////////////////////////////////////////////
