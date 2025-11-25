/////////////////////////////////////////////////////////////////////////////
//@doc CODRectComponent
//@module OdRectComp.h | Interface of the <c CODRectComponent> class.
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

#ifndef __ODRECTCOMP_H__
#define __ODRECTCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
//@doc CODRectComponent
//
//@class Rectangle component.
//
// The following properties are added to the component by this class:
//
// OD_PROP_LINE, OD_PROP_FILL
//
//@base public | CODPointComponent
//
//@xref <t Component Property Identifiers>
//
class CODRectComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODRectComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODRectComponent();
	//@cmember
	/* Copy constructor. */
	CODRectComponent(const CODRectComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODRectComponent();

	//@cmember
	/* Creates the rectangle component from a CRect object. */
	BOOL Create(CRect rect);
	//@cmember
	/* Creates the rectangle component from boundary information. */
	BOOL Create(int nLeft, int nTop, int nRight, int nBottom);

	//@cmember
	/* Assignment operator: sets the component's attributes equal to	that of the r-value component. */
	CODRectComponent& operator=(const CODRectComponent& src);
	//@cmember
	/* Creates a copy of this component. */
	virtual CODComponent* Dup() const;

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
	SFL_PROPERTY_MAP(CODRectComponent)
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

#endif // __ODRECTCOMP_H__

/////////////////////////////////////////////////////////////////////////////
