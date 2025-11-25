/////////////////////////////////////////////////////////////////////////////
//@doc CODPortComponent
//@module OdPortComp.h | Interface of the <c CODPortComponent> class.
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
#pragma once
#ifndef __ODPORTCOMP_H__
#define __ODPORTCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

class CODSymbolComponent;

/////////////////////////////////////////////////////////////////////////////
// CODPortComponent
//
//@class A port defines a location on a symbol at which other symbols
// can be attached. Symbols are attached by creating connections between
// ports using <c CODConnection> objects. The connection binds together
// two ports and maintains the relationship between the two symbols. A
// port is always owned by exactly one symbol. Ports are components, and
// therefore can be visible or invisible. Derived port classes must
// override <mf CODComponent::OnDraw> in order to provide a visual
// representation of the port.
//
//@base public | CODPointComponent
//
class CODPortComponent : public CODPointComponent
{
	DECLARE_SERIAL(CODPortComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODPortComponent();
	//@cmember
	/* Constructor. */
	CODPortComponent(CODSymbolComponent* pOwner);
	//@cmember
	/* Copy constructor. */
	CODPortComponent(const CODPortComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODPortComponent();

	//@cmember
	/* Creates the component and initializes the data members. */
	BOOL Create(const CPoint& ptLocation);

	//@cmember
	/* Sets this port equal to the one passed in. */
	CODPortComponent& operator=(const CODPortComponent& src);
	//@cmember
	/* Creates a new copy of this port. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* A pointer to the symbol which owns this port. */
	CODSymbolComponent* m_pOwner;
	//@cmember
	/* Indicates if symbols linking to this port can cross or overlap the bounds of the owner symbol.*/
	BOOL m_bAttachAtPerimeter;

// Operations
public:
	//@cmember
	/* Get pointer to symbol that owns this port. */
	CODSymbolComponent* GetOwner();
	//@cmember
	/* Set pointer to symbol that owns this port. */
	void SetOwner(CODSymbolComponent* pOwner);

	//@cmember
	/* Gets the location of the port. */
	CPoint GetLocation() const;
	//@cmember
	/* Sets the location of the port. */
	void SetLocation(const CPoint& ptLocation);

	//@cmember
	/* Sets flag that indicates if symbols linking to this port can cross or overlap the bounds of the owner symbol.*/
	void SetPerimeterAttachFlag(const BOOL bAttachAtPerimeter);

	//@cmember
	/* Indicates if symbols linking to this port can cross or overlap the bounds of the owner symbol.*/
	BOOL MustAttachAtPerimeter() const;

	//@cmember
	/* Returns boolean that indicates if the port can accept a new connection. */
	BOOL AcceptConnection(CODPortComponent* pPort);

	//@cmember
	/* Draws the port. */
	virtual void OnDraw(CDC* pDC);

	//@cmember
	/* Tests to see if the port contains the given point. */
	BOOL HitTest(const CPoint& ptTest, const int nSlop = 0);

	//@cmember
	/* Gets the center points of the control handles. Ports do not have selection handles, so in this case an empty list is returned.*/
	virtual void GetHandles(CODPointArray* pHandleArray, BOOL bVertexHandles = FALSE);

	//@cmember
	/* Serialize the component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
public:
	SFL_PROPERTY_MAP(CODPortComponent)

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
// CODPortComponent inline methods

//@mfunc Gets the symbol who owns this port.
//@rdesc A pointer to the owner.
inline CODSymbolComponent* CODPortComponent::GetOwner()
{
	return m_pOwner;
}

//@mfunc Sets flag that indicates if symbols linking to this port can cross or
// overlap the bounds of the owner symbol.
//@parm Boolean flag.
inline void CODPortComponent::SetPerimeterAttachFlag(const BOOL bAttachAtPerimeter)
{
	m_bAttachAtPerimeter = bAttachAtPerimeter;
}

//@mfunc Indicates if symbols linking to this port can cross or overlap
// the bounds of the owner symbol.
//@rdesc Boolean flag.
inline BOOL CODPortComponent::MustAttachAtPerimeter() const
{
	return m_bAttachAtPerimeter;
}

/////////////////////////////////////////////////////////////////////////////
// CODPortComponent member variable descriptions

///////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODPortSet | An <c MvcSet_T> of <c CODPortComponent> pointers.
typedef sfl::CCArray_T<CODPortComponent*,CODPortComponent*> CODPortSet;

//@type CODPortIterator | An iterator for CODPortSet collections.
typedef sfl::Iterator_T<CODPortComponent*> CODPortIterator;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPORTCOMP_H__

/////////////////////////////////////////////////////////////////////////////
