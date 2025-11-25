/////////////////////////////////////////////////////////////////////////////
//@doc CODEndpoint
//@module OdEndpoint.h | Interface of the <c CODEndpoint> class.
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

#ifndef __ODENDPOINT_H__
#define __ODENDPOINT_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODEndpoint

//@class Line endpoint representation. This class draws nothing by default.
// It should be overridden to create endpoints.
//@base public | CObject
//@xref <c CODArrowEndpoint> <c CODDiamondEndpoint>
class CODEndpoint : public CObject
{
	DECLARE_SERIAL(CODEndpoint)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODEndpoint();
	//@cmember
	/* Copy constructor. */
	CODEndpoint(const CODEndpoint& src);
	//@cmember
	/* Destructor. */
	virtual ~CODEndpoint();

	//@cmember
	/* Assignment operator. */
	CODEndpoint& operator=(const CODEndpoint& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODEndpoint* Dup() const;

// Attributes
protected:
	//@cmember
	/* Source of the line segment the endpoint is on. */
	CPoint m_ptSource;
	//@cmember
	/* Target of the line segment the enpoint is on. This is where the enpoint will be drawn. */
	CPoint m_ptTarget;

public:
	//@cmember
	/* Gets the current values for the endpoints of the line segment this endpoint is on. */
	void GetEndpoints(CPoint& ptSource, CPoint& ptTarget);
	//@cmember
	/* Sets the endpoints of the line segment the endpoint is on. */
	void SetEndpoints(CPoint ptSource, CPoint ptTarget);

// Operations
public:
	//@cmember
	/* Draws the endpoint. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Calculate the region occupied by the endpoint. */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Serializes the endpoint. */
	virtual void Serialize(CArchive& ar);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODEndpoint inline methods

//@mfunc Gets the current values for the endpoints of the line segment this 
// endpoint is on.
//@rdesc void
//@parm The reference to place the source endpoint.
//@parm The reference to place the target endpoint.
inline void CODEndpoint::GetEndpoints(CPoint& ptSource, CPoint& ptTarget)
{ 
	ptSource = m_ptSource; 
	ptTarget = m_ptTarget; 
}

//@mfunc Sets the endpoints of the line segment the endpoint is on. These 
// points should already be transformed and ready to draw with.
//@rdesc void
//@parm The source point of the line segment.
//@parm The target point of the line segment. The endpoint will be drawn
// on this end.
inline void CODEndpoint::SetEndpoints(CPoint ptSource, CPoint ptTarget)
{ 
	m_ptSource = ptSource; 
	m_ptTarget = ptTarget; 
}

/////////////////////////////////////////////////////////////////////////////
// CODEndpoint member variable descriptions

//@mdata CODPoint | CODEndpoint | m_ptSource | Source of the line segment 
// the endpoint is on.
//@mdata CODPoint | CODEndpoint | m_ptTarget | Target of the line segment 
// the endpoint is on. This is where the enpoint will be drawn.

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODENDPOINT_H__

/////////////////////////////////////////////////////////////////////////////
