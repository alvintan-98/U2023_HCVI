/////////////////////////////////////////////////////////////////////////////
//@doc CODEllipseComponent
//@module OdEllipseComp.h | Interface of the <c CODEllipseComponent> class.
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

#ifndef __ODELLIPSECOMP_H__
#define __ODELLIPSECOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODEllipseComponent
//
//@class The ellipse component renders an ellipse within a given bounding
// rectangle. In order to support rotation for ellipses, four bezier curves
// are used to approximate the ellipse. The local points for the ellipse
// define a rectangle which is used to calculate the control points of the
// bezier curves. Once the control points are calculated, they are transformed
// into world points in order to apply translation, scaling, and rotation to
// the ellipse. The function <mf CODEllipseComponent::CalculateEllipse> is
// responsible for calculating the thirteen control points for the four
// bezier curves based on a given rectangle.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_FILL
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODEllipseComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODEllipseComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODEllipseComponent();
	//@cmember
	/* Copy constructor. */
	CODEllipseComponent(const CODEllipseComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODEllipseComponent();

	//@cmember
	/* Creates the ellipse component within a rectangle. */
	BOOL Create(CRect rcCreate);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to that of the r-value component.*/
	CODEllipseComponent& operator=(const CODEllipseComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember,menum
	/* Number of points comprising the ellipse. */
	enum {
		OD_ELLIPSE_POINTS = 13  //@@emem Ellipse approximated using 13 points.
	};

// Operations
public:
	//@cmember
	/* Creates GDI objects and sets up the device context for drawing. */
	virtual void OnPrepareDC(CDC* pDC);
	//@cmember
	/* Draw the ellipse. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Calculates the component region. */
	virtual void CalculateRgn(CODRgn* pRgn);
	//@cmember
	/* Gets the component control handles. */
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);
	//@cmember
	/* Calculates the new position of a vertex given an offset. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);
	//@cmember
	/* Calculates points of the ellipse. */
	void CalculateEllipse(const CRect& rect, float* lpPointsX, float* lpPointsY);
	//@cmember
	/* Sets the local bounds for the ellipse. */
	void SetLocalBounds(const CRect& rcLocal);
	//@cmember
	/* Calculates the bezier control points and transforms them to world coordinates. */
	void CalcDrawingPoints();

	//@cmember
	/* Serialize the ellipse component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODEllipseComponent)

private:
	/* Registers property meta-data. */
	bool RegisterProperties();



// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif //_DEBUG
};

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //__ODELLIPSECOMP_H__

/////////////////////////////////////////////////////////////////////////////
