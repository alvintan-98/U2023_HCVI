/////////////////////////////////////////////////////////////////////////////
//@doc CODLineComponent
//@module OdLineComp.h | Interface of the <c CODLineComponent> class.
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

#ifndef __ODLINECOMP_H__
#define __ODLINECOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

//@const Default padding for orthogonal lines.
const CRect odg_rcOrthogonalLinePadding = CRect(50,50,50,50);

/////////////////////////////////////////////////////////////////////////////
//@doc CODLineComponent
//
//@class A line component is one or more line segments consisting of two or
// more vertices. The <mf CODLineComponent::Create> method allows the caller
// to supply the set of vertices for the line. Endpoint objects can be
// attached to a line by calling the functions <mf CODLineComponent::SetSourceEndpoint>
// and <mf CODLineComponent::SetTargetEndpoint>. An endpoint is an object that
// is derived from the <c CODEndpoint> class and that draws an adornment, such
// as an arrow or circle, for either endpoint of a line.
//
// The boolean property OD_PROP_ORTHOGONAL can be set for a line component to
// force the line to maintain 90 degree angles at each vertex. The
// <mf CODLineComponent::SetOrthogonal> method sets the OD_PROP_ORTHOGONAL
// property and the <mf CODLineComponent::IsOrthogonal> method returns the
// value of the OD_PROP_ORTHOGONAL property. The
// <mf CODLineComponent::TestOrthogonality> method tests the angle at each
// vertex to verify that all angles are 90 degrees.  The
// <mf CODLineComponent::MakeOrthogonal> adjusts the vertices of the line
// so that all angles are 90 degrees. The MakeOrthogonal method uses the
// integer properties to determine the minimum amount of spacing between
// vertices when line segments must be added to make the line orthogonal:
// OD_PROP_LINEPAD_LEFT, OD_PROP_LINEPAD_TOP, OD_PROP_LINEPAD_RIGHT,
// OD_PROP_LINEPAD_BOTTOM.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_ORTHOGONAL, OD_PROP_LINEPAD_LEFT,
// OD_PROP_LINEPAD_TOP, OD_PROP_LINEPAD_RIGHT,
// OD_PROP_LINEPAD_BOTTOM.
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODLineComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODLineComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODLineComponent();
	//@cmember
	/* Copy constructor. */
	CODLineComponent(const CODLineComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODLineComponent();

	//@cmember
	/* Creates the line component from an array of points. */
	BOOL Create(CODPointArray* pPointArray);
	//@cmember
	/* Creates the line component from an array of points. */
	BOOL Create(LPPOINT lpPoints, int nCount);

	//@cmember
	/* Assignment operator. */
	CODLineComponent& operator=(const CODLineComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* Representation of the source endpoint. */
	CODEndpoint* m_pSourceEndpoint;
	//@cmember
	/* Representation of the target endpoint. */
	CODEndpoint* m_pTargetEndpoint;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Endpoint manipulation

	//@cmember
	/* Gets the representation of the source endpoint. */
	CODEndpoint* GetSourceEndpoint();
	//@cmember
	/* Sets the representation of the source endpoint. */
	void SetSourceEndpoint(CODEndpoint* pEndpoint);

	//@cmember
	/* Gets the representation of the target endpoint. */
	CODEndpoint* GetTargetEndpoint();
	//@cmember
	/* Sets the representation of the target endpoint. */
	void SetTargetEndpoint(CODEndpoint* pEndpoint);

	/////////////////////////////////////////////////////////////////////////
	// Line calculations

	//@cmember
	/* Gets the total length of the line. */
	int GetLineLength();
	//@cmember
	/* Finds the point at a certain percentage along the line. */
	CPoint FindPercentageAlong(int nPercent);
	//@cmember
	/* Finds the point at a certain percentage along the line. */
	CPoint FindPercentageAlong(int nPercent, int& nVertex1, int& nVertex2);

	/////////////////////////////////////////////////////////////////////////
	// Orthogonal (right angle) methods

	//@cmember
	/* Returns boolean that indicates if 90 degree angles are enforced. */
	BOOL IsOrthogonal() const;
	//@cmember
	/* Sets boolean that indicates if 90 degree angles should be enforced. */
	void SetOrthogonal(const BOOL bFlag);
	//@cmember
	/* Determines if the line is currently orthogonal. */
	virtual BOOL TestOrthogonality() const;

	//@cmember
	/* Updates the points in the line so that it is orthogonal. */
	void MakeOrthogonal();
	//@cmember
	/* Updates the points in the line so that it is orthogonal. */
	void MakeOrthogonal(const CSize& szDirEndPt1,
	                    const CSize& szDirEndPt2);

	//@cmember
	/* Calculates a direction vector for each endpoint. */
	virtual void CalcEndpointDirections(CSize& szDirPt1, CSize& szDirPt2);
	//@cmember
	/* Returns a point orthogonal to the two endpoints of the line. */
	virtual CPoint GetOrthogonalPoint(const int nRow, const int nCol, const CRect& rcPadding);
	//@cmember
	/* Returns the set of points needed to connect the endpoints of the line using
	   line segments that form 90 degree angles. */
	virtual void CalcOrthogonalPoints(CODPointArray& ptsOut,
	                                  const CSize& szDirEndPt1,
	                                  const CSize& szDirEndPt2);

	/////////////////////////////////////////////////////////////////////////
	// Vertex manipulation

	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);
	//@cmember
	/* Returns non-zero if a vertex can be inserted (lines always 
     can have additional vertices so this override always returns TRUE. */
	virtual BOOL CanInsertVertex();
	//@cmember
	/* Returns non-zero if a vertex can be deleted (lines can have no fewer than 2 vertices). */
	virtual BOOL CanDeleteVertex();

	/////////////////////////////////////////////////////////////////////////
	// Draw methods

	//@cmember
	/* Draws the line. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Draws the source endpoint. */
	virtual void DrawSourceEndpoint(CDC* pDC);
	//@cmember
	/* Draws the target endpoint. */
	virtual void DrawTargetEndpoint(CDC* pDC);

	/////////////////////////////////////////////////////////////////////////
	// Region and bounding rectangle methods

	//@cmember
	/* Returns a region surrounding the edges of the component.
	   In the case of a line component, it is the same as the normal region. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Calculates the region of the window taken up by the line component.  */
	virtual void CalculateRgn(CODRgn* pRgn);

	/////////////////////////////////////////////////////////////////////////
	// Serialization

	//@cmember
	/* Serializes the line component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODLineComponent)
private:
	/* Registers property meta-data. */
	bool RegisterProperties();

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

///////////////////////////////////////////////////////////////////////////
// CODLineComponent inline methods

//@mfunc Gets the representation of the source endpoint.
//@rdesc A pointer to the source endpoint object.
inline CODEndpoint* CODLineComponent::GetSourceEndpoint() 
{ 
	return m_pSourceEndpoint; 
}

//@mfunc Gets the representation of the target endpoint.
//@rdesc A pointer to the target endpoint object.
inline CODEndpoint* CODLineComponent::GetTargetEndpoint() 
{ 
	return m_pTargetEndpoint; 
}

//@mfunc Determines whether a vertex can be inserted.
//@rdesc Always TRUE as lines are not limited to any number of vertices.
inline BOOL CODLineComponent::CanInsertVertex()
{
	return TRUE;
}

//@mfunc Determines whether a vertex can be deleted.
//@rdesc Non-zero (vertices may be deleted) if the point count is greater
//    than 2.
inline BOOL CODLineComponent::CanDeleteVertex()
{
	return (m_nPointCount > 2);
}

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINECOMP_H__

///////////////////////////////////////////////////////////////////////////
