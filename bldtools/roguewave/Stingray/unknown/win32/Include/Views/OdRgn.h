/////////////////////////////////////////////////////////////////////////////
//@doc CODRgn
//@module OdRgn.h | Interface of the <c CODRgn> class.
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
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODRGN_H__
#define __ODRGN_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODRgn

//@class A region object defines a shape or area as a set of polygons.
// The mesh of polygons maintained by the region is useful for calculating
// the bounding rectangle of complex objects and also for hit testing.
// Curves are translated into regions by approximating them as polygons.
class CODRgn
{
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODRgn();
	//@cmember
	/* Copy constructor. */
	CODRgn(const CODRgn& rgn);
	//@cmember
	/* Destructor. */
	virtual ~CODRgn();

// Creation
public:
	//@cmember
	/* Create the region from a polyline. */
	void CreateLineRgn(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Create the region from a polygon. */
	void CreatePolygonRgn(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Create the region from a curve. */
	void CreateCurveRgn(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Create the region from a closed curve. */
	void CreateClosedCurveRgn(LPPOINT lpPoints, int nCount);

// Attributes
protected:
	//@cmember
	/* Bounding rectangle defined by the region. */
	CRect m_rcBounds;
	//@cmember
	/* Points used to convert a curve to a set of polygons. */
	CODPointArray* m_pApprox;
	//@cmember
	/* Set of polygons that define the region. */
	CArray<CODPolygonRgn, const CODPolygonRgn&> m_arPolygons;

public:
	//@cmember
	/* Return the bounding rectangle of the region. */
	CRect GetBounds() const;
	//@cmember
	/* Get the number of polygons used to define the region. */
	int GetPolygonCount() const;
	//@cmember
	/* Get a specified polygon of the region. */
	const CODPolygonRgn& GetPolygon(int nIndex) const;
	//@cmember
	/* Set a specified polygon of the region. */
	void SetPolygon(int nIndex, const CODPolygonRgn& rgn);
	//@cmember
	/* Return the bounding rectangle of a given polygon. */
	CRect GetPolygonBounds(int nIndex) const;

// Operations
public:
	//@cmember
	/* Compare two regions for equality. */
	BOOL operator==(const CODRgn& rgn) const;
	//@cmember
	/* Compare two regions for inequality. */
	BOOL operator!=(const CODRgn& rgn) const;
	//@cmember
	/* Assign one region to another region. */
	CODRgn& operator=(const CODRgn& rgn);

	//@cmember
	/* Determines if the specified point is within the region. */
	BOOL PtInRegion(POINT ptLog, int nPadding = 0);
	//@cmember
	/* Determines which subregion of the point falls into, if any. */
	int PtInSubregion(POINT ptLog, int nPadding = 0);
	//@cmember
	/* Add a specified region to this region. */
	void CombineRgn(const CODRgn& rgn);
	//@cmember
	/* Recalculate the bounding rectangle of the region. */
	void UpdateBounds();

	//@cmember
	/* Remove all polygons from a region. */
	void Empty();
	//@cmember
	/* Apply a transformation to the polygons in a region. */
	CODRgn Transform(CODTransform* pXform) const;
	//@cmember
	/* Apply the inverse of a transformation to the polygons in a region.*/
	CODRgn InvTransform(CODTransform* pXform) const;

// Implementation
public:
	//@cmember
	/* Calculates the region of a line segment. */
	CODPolygonRgn CalcLineSegmentRgn(CPoint pt0, CPoint pt1);
	//@cmember
	/* Calculates a linear approximation from a set of points that define a bezier curve. */
	void CurveToPolyline(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Approximates a curve by creating a series of line segments. */
	void ApproximateCurve(float x0, float y0, float x1, float y1, float x2, float y2, float x3, float y3);
	//@cmember
	/* Determines if a curve can be approximated by a line. */
	BOOL CanApproximate(float x0, float y0, float x1, float y1, float x2, float y2);
	//@cmember
	/* Adds a line segment to the approximation array. */
	void AddApproximation(float x0, float y0, float x1, float y1);
	//@cmember
	/* Finds the midpoint of a line. */
	void Midpoint(float x0, float y0, float x1, float y1, float& midX, float& midY);
	//@cmember
	/* Finds the boundary point given points of a line. */
	CPoint GetBoundaryPoint(LPPOINT ptNear, LPPOINT ptFar, int nSpacing=0) const;
};

/////////////////////////////////////////////////////////////////////////////
// CODRgn inline methods

//@mfunc Gets the bounding rectangle defined by the region.
//@rdesc A CRect object describing the bounding box.
inline CRect CODRgn::GetBounds() const
{
	return m_rcBounds;
}

//@mfunc Gets the count of polygons that make up this region.
//@rdesc The count of CODPolygonRgn objects that define this region.
inline int CODRgn::GetPolygonCount() const
{
	return static_cast<int>(m_arPolygons.GetSize());
}

//@mfunc Removes all of the polygons, making this a null region.
//@rdesc void
inline void CODRgn::Empty()
{
	m_arPolygons.RemoveAll();
	m_rcBounds = CRect(0,0,0,0);
}

//@mfunc Retrieves one of the individual polygons that make up the region.
//@rdesc The polygon at the supplied index.
//@parm The index of the polygon to retrieve from the array of polygons.
inline const CODPolygonRgn& CODRgn::GetPolygon(int nIndex) const
{
	CODRgn* pThis = const_cast<CODRgn*>(this);
	return pThis->m_arPolygons.ElementAt(nIndex);
}

//@mfunc Return the bounding rectangle of a given polygon.
//@rdesc Bounding rectangle of the given polygon.
//@parm The index of the polygon.
inline CRect CODRgn::GetPolygonBounds(int nIndex) const
{
	CODRgn* pThis = const_cast<CODRgn*>(this);
	return pThis->m_arPolygons.ElementAt(nIndex).GetBounds();
}

//@mfunc Sets one of the individual polygons in the region.
//@rdesc void
//@parm The index of the polygon to set.
//@parm The polygon region to set in the array.
inline void CODRgn::SetPolygon(int nIndex, const CODPolygonRgn& rgn)
{
	m_arPolygons.SetAt(nIndex, rgn);
}

//@mfunc Finds the midpoint of a line.
//@rdesc void
//@parm The x coordinate of the start of the line.
//@parm The y coordinate of the start of the line.
//@parm The x coordinate of the end of the line.
//@parm The y coordinate of the end of the line.
//@parm A reference that is set x coordinate of the midpoint.
//@parm A reference that is set y coordinate of the midpoint.
inline void CODRgn::Midpoint(float x0, float y0, float x1, float y1, float& midX, float& midY) 
{
	midX = (x0 + x1) / 2.0f;
	midY = (y0 + y1) / 2.0f;
}

/////////////////////////////////////////////////////////////////////////////
// CODRgn member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODRGN_H__

/////////////////////////////////////////////////////////////////////////////
