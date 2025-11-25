/////////////////////////////////////////////////////////////////////////////
//@doc CODPolygonRgn
//@module OdPolygonRgn.h | Interface of the <c CODPolygonRgn> class.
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

#ifndef __ODPOLYGONRGN_H__
#define __ODPOLYGONRGN_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODPolygonRgn

//@class An individual polygon that defines a piece of a <c CODRgn> object.
// Polygon regions can have a minimum of two points, thus defining a line.
// For friendlier hit testing on these regions, a padding value can be passed
// in. Polygon regions are always defined in logical coordinates.
class CODPolygonRgn
{
// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPolygonRgn();
	//@cmember
	/* Copy constructor. */
	CODPolygonRgn(const CODPolygonRgn& rgn);
	//@cmember
	/* Constructor. */
	CODPolygonRgn(LPPOINT lpPoints, int nCount);
	//@cmember
	/* Destructor. */
	virtual ~CODPolygonRgn();

// Attributes
protected:
	//@cmember
	/* The bounding rectangle of this polygon. */
	CRect m_rcBounds;
	//@cmember
	/* An array of points defining the polygon. */
	LPPOINT m_lpPoints;
	//@cmember
	/* The number of points in the polygon. */
	int m_nPointCount;

public:
	//@cmember
	/* Gets the bounding rectangle of the polygon. */
	CRect GetBounds() const;

	//@cmember
	/* Gets the array of points that define the polygon. */
	LPPOINT GetPoints() const;
	//@cmember
	/* Gets an individual point from the array of points. */
	CPoint GetPoint(int nIndex) const;
	//@cmember
	/* Gets the number of points in the polygon. */
	int GetPointCount() const;

// Operations
public:
	//@cmember
	/* Tests for equality between this polygon region and another. */
	BOOL operator==(CODPolygonRgn rgn) const;
	//@cmember
	/* Test for inequlity between this polygon region and another. */
	BOOL operator!=(CODPolygonRgn rgn) const;
	//@cmember
	/* Sets this polygon region equal to another. */
	CODPolygonRgn& operator=(const CODPolygonRgn& rgn);

	//@cmember
	/* Updates the bounding rectangle of the polygon region. */
	void UpdateBounds();
	//@cmember
	/* Determines if a point is within this region. */
	BOOL PtInRegion(POINT point, int nPadding = 0) const;

	//@cmember
	/* Applies a transformation matrix to the coordinates of this polygon region. */
	CODPolygonRgn Transform(CODTransform* pXform) const;
	//@cmember
	/* Applies the inverse of a transformation matrix to the coordinates of this polygon region.  */
	CODPolygonRgn InvTransform(CODTransform* pXform) const;
};

/////////////////////////////////////////////////////////////////////////////
// CODPolygonRgn inline methods

//@mfunc Gets the bounding rectangle of the polygon region.
//@rdesc The CRect defining the bounds of the region.
inline CRect CODPolygonRgn::GetBounds() const
{
	return m_rcBounds;
}

//@mfunc Gets the array of points that define the polygon region.
//@rdesc A pointer to the array of points in this class.
inline LPPOINT CODPolygonRgn::GetPoints() const
{
	return m_lpPoints;
}

//@mfunc Gets the number of points in this polygon.
//@rdesc The count of points that make up the polygon.
inline int CODPolygonRgn::GetPointCount() const
{
	return m_nPointCount;
}

//@mfunc Updates the bounding rectangle of the polygon region.
//@rdesc void
inline void CODPolygonRgn::UpdateBounds()
{
	m_rcBounds = CODGlobal::MakeBoundingRect(m_lpPoints, m_nPointCount);
}

/////////////////////////////////////////////////////////////////////////////
// CODPolygonRgn member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPOLYGONRGN_H__

/////////////////////////////////////////////////////////////////////////////
