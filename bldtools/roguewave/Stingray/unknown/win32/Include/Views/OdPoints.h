/////////////////////////////////////////////////////////////////////////////
//@doc IODPoints
//@module OdPoints.h | <c IODPoints> interface.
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
// <nl>Created: 11/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODPOINTS_H__
#define __ODPOINTS_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@type CODPointArray | A CArray of CPoint objects.
typedef CArray<CPoint,CPoint> CODPointArray;

/////////////////////////////////////////////////////////////////////////////
//@doc IODPoints
//
//@class Interface to a set of points.
//
//@xref <c CODPointComponent>
//
class IODPoints : public IODObject
{
public:
	//@cmember
	/* Returns the number of points. */
	virtual int GetPointCount() const = 0;
	//@cmember
	/* Retrieve all points into an array. */
	virtual int GetPoints(LPPOINT lpPoints) const = 0;
	//@cmember
	/* Retrieve all points into an array. */
	virtual int GetPoints(CODPointArray& ptArray) const = 0;
	//@cmember
	/* Sets all points from an array. */
	virtual void SetPoints(LPPOINT lpPoints, const int nCount) = 0;
	//@cmember
	/* Sets all points from an array. */
	virtual void SetPoints(const CODPointArray& ptArray) = 0;
};

/////////////////////////////////////////////////////////////////////////////
//@doc IODVertices
//
//@class Interface to a set of vertices.
//
//@xref <c IODPoints>, <c CODPointComponent>
//
class IODVertices : public IODPoints
{
public:
	//@cmember
	/* Gets one of the vertices of the component. */
	virtual CPoint GetVertex(const int nIndex) const = 0;
	//@cmember
	/* Sets the value of a vertex. */
	virtual CPoint SetVertex(const int nIndex, const CPoint& ptVertex) = 0;
	//@cmember
	/* Adds a vertex to the component. */
	virtual void AddVertex(const CPoint& ptVertex) = 0;
	//@cmember
	/* Inserts a vertex into the component. */
	virtual void InsertVertex(const int nIndex, const CPoint& ptVertex) = 0;
	//@cmember
	/* Removes a vertex from the component. */
	virtual CPoint DeleteVertex(const int nIndex) = 0;
	//@cmember
	/* Moves one of the component's vertices. */
	virtual OD_MOVEVERTEX_RC MoveVertex(int nIndex, int nOffsetX, int nOffsetY) = 0;
	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY) = 0;
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPOINTS_H__

/////////////////////////////////////////////////////////////////////////////
