/////////////////////////////////////////////////////////////////////////////
//@doc CODCurveComponent
//@module OdCurveComp.h | Interface of the <c CODCurveComponent> class.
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
// <nl>Created: 1/98
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODCURVECOMP_H__
#define __ODCURVECOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODCurveComponent
//
//@class Curve component.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODCurveComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODCurveComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODCurveComponent();
	//@cmember
	/* Copy constructor. */
	CODCurveComponent(const CODCurveComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODCurveComponent();

	//@cmember
	/* Creates the Curve component from a set of control points */
	BOOL Create(CODPointArray* pPointArray);

	//@cmember
	/* Creates the Curve component from a set of control points */
	BOOL Create(LPPOINT lpPoints, int nCount);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to
	   that of the r-value component. */
	CODCurveComponent& operator=(const CODCurveComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

// Attributes
public:

	//@cmember
	/* Returns Non-zero if a vertex can be deleted from the component. */
	virtual BOOL CanDeleteVertex();
	//@cmember
	/* Returns Non-zero if a vertex can be inserted into the component. */
	virtual BOOL CanInsertVertex();

// Operations
public:
	//@cmember
	/* Draw the Curve. */
	virtual void OnDraw(CDC* pDC);
	//@cmember
	/* Returns a region surrounding the edges of the component. 
	   In the case of a curve component, it is the same as the normal region. */
	virtual CODRgn GetEdgeRgn();

	//@cmember
	/* Calculate the region occupied by the component. */
	virtual void CalculateRgn(CODRgn* pRgn);

	//@cmember
	/* Serialize the Curve component. */
	virtual void Serialize(CArchive& ar);

	//@cmember
	/* Get the number of splines in the curve */
	int GetNumSplines() const;

	//@cmember
	/* Calculate the number of splines in a curve based on the number of points.  */
	int CalcSplineCount(const int nPts);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODCurveComponent)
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
// CODPolygonComponent inline methods

//@mfunc Returns whether a vertex can be inserted into the component.
//@rdesc Non-zero if a vertex can be inserted; otherwize zero.
inline BOOL CODCurveComponent::CanInsertVertex()
{
	return FALSE;
}

//@mfunc Returns whether a vertex can be deleted into the component.
//@rdesc Non-zero if a vertex can be deleted; otherwize zero.
inline BOOL CODCurveComponent::CanDeleteVertex()
{
	return FALSE;
}

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //__ODCURVECOMP_H__

/////////////////////////////////////////////////////////////////////////////
