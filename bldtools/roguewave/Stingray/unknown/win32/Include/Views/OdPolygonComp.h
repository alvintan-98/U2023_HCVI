/////////////////////////////////////////////////////////////////////////////
//@doc CODPolygonComponent
//@module OdPolygonComp.h | Interface of the <c CODPolygonComponent> class.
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

#ifndef __ODPOLYGONCOMP_H__
#define __ODPOLYGONCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODPolygonComponent

//@class Polygon component.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_FILL
//
//@base public | CODFilledComponent
//
//@xref <t Component Property Identifiers>
//
class CODPolygonComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODPolygonComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPolygonComponent();
	//@cmember
	/* Copy constructor. */
	CODPolygonComponent(const CODPolygonComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODPolygonComponent();

	//@cmember
	/* Creates the polygon from an array of CPoints. */
	BOOL Create(CODPointArray* pPointArray);
	//@cmember
	/* Creates the polygon from an array of points. */
	BOOL Create(LPPOINT lpPoints, int nCount);


	//@cmember
	/* Assignment operator: sets the component's attributes equal to that of the r-value component. */
	CODPolygonComponent& operator=(const CODPolygonComponent& src);
	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

// Attributes
public:
	//@cmember
	/* Determines whether a vertex may be deleted from the component 
    (this override always returns TRUE as there is no preset limit on
    the number of vertices in a polygon component). */
	virtual BOOL CanInsertVertex();
	//@cmember
	/* Determines if a vertex may be removed from the component
 (thisoverride returns non-zero if the number of vertices is greater than three). */
	virtual BOOL CanDeleteVertex();

// Operations
public:
	//@cmember
	/* Draws the polygon. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Serializes the polygon component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODPolygonComponent)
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

/////////////////////////////////////////////////////////////////////////////
// CODPolygonComponent inline methods

//@mfunc Determines whether a vertex may be added to the component.
//@rdesc Always TRUE, as there is no limit on the number of vertices for a
//    polygon component.
inline BOOL CODPolygonComponent::CanInsertVertex()
{
	return TRUE;
}

//@mfunc Determines whether a vertex may be removed from the component.
//@rdesc Non-zero (a vertex may be deleted) if the number of vertices is
//    greater than three.
inline BOOL CODPolygonComponent::CanDeleteVertex()
{
	return (m_nPointCount > 3);
}

///////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPOLYGONCOMP_H__

///////////////////////////////////////////////////////////////////////////
