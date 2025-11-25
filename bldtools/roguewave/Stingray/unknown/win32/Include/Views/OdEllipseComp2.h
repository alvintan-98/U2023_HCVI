/////////////////////////////////////////////////////////////////////////////
//@doc CODEllipseComponent2
//@module OdEllipseComp2.h | Interface of the <c CODEllipseComponent2> class.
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
// <nl>Created: 11/99
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODELLIPSECOMP2_H__
#define __ODELLIPSECOMP2_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODEllipseComponent2
//
//@class Ellipse2 component. This version of the ellipse class displays
// itself using the GDI ellipse function. This class does not support
// rotation. The Ellipse and Ellipse2 classes are incompatible.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_FILL
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODEllipseComponent2 : public CODPointComponent
{
	DECLARE_SERIAL(CODEllipseComponent2)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODEllipseComponent2();
	//@cmember
	/* Copy constructor. */
	CODEllipseComponent2(const CODEllipseComponent2& src);
	//@cmember
	/* Destructor. */
	virtual ~CODEllipseComponent2();

	//@cmember
	/* Creates the rectangle component from a CRect object. */
	BOOL Create(CRect rect);
	//@cmember
	/* Creates the rectangle component from boundary information. */
	BOOL Create(int nLeft, int nTop, int nRight, int nBottom);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to	that of the r-value component. */
	CODEllipseComponent2& operator=(const CODEllipseComponent2& src);
	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

	//@cmember
	/* Assigns default properties to this component. */
	virtual void AssignDefaultProperties(CODPropertySet* pDefaults = NULL);
// Operations
public:
	//@cmember
	/* Draws the rectangle component. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Calculates the new position of a vertex being moved. */
	virtual OD_MOVEVERTEX_RC CalculateMovedVertices(int nIndex, int nOffsetX, int nOffsetY);

	//@cmember
	/* Serializes the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODEllipseComponent2)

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

#endif // __ODELLIPSECOMP2_H__

/////////////////////////////////////////////////////////////////////////////
