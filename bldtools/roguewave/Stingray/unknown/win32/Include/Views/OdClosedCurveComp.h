/////////////////////////////////////////////////////////////////////////////
//@doc CODClosedCurveComponent
//@module OdClosedCurveComp.h | Interface of the <c CODClosedCurveComponent> 
// class.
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

#ifndef __ODCLOSEDCURVECOMP_H__
#define __ODCLOSEDCURVECOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODClosedCurveComponent
//
//@class Closed curve component.
//
// The following properties are added to the component by this class:
//
// OD_PROP_FILL
//
//@base public | CODCurveComponent
//
//@xref <t Component Property Identifiers>
//
class CODClosedCurveComponent : public CODCurveComponent
{
	DECLARE_SERIAL(CODClosedCurveComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODClosedCurveComponent();
	//@cmember
	/* Copy constructor. */
	CODClosedCurveComponent(const CODClosedCurveComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODClosedCurveComponent();

	//@cmember
	/* Creates the Curve component from a set of control points. */
	BOOL Create(CODPointArray* pPointArray);

	//@cmember
	/* Creates the Curve component from a set of control points. */
	BOOL Create(LPPOINT lpPoints, int nCount);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to	that of the r-value component. */
	CODClosedCurveComponent& operator=(const CODClosedCurveComponent& src);

	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

// Operations
public:
	//@cmember
	/* Draw the Curve. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Returns a region surrounding the edges of the component. */
	virtual CODRgn GetEdgeRgn();
	//@cmember
	/* Calculates the region taken up on the diagram by this component.*/
	virtual void CalculateRgn(CODRgn* pRgn);

	//@cmember
	/* Serialize the Curve component. */
	virtual void Serialize(CArchive& ar);

	
	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODClosedCurveComponent)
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

#endif //__ODCLOSEDCURVECOMP_H__

/////////////////////////////////////////////////////////////////////////////
