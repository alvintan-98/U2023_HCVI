/////////////////////////////////////////////////////////////////////////////
//@doc CODLabelComponent
//@module OdLabelComp.h | Interface of the <c CODLabelComponent> class.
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
// <nl>Created: 2/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODLABELCOMP_H__
#define __ODLABELCOMP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODLabelComponent
//
//@class A label is a type of text component that is attached to a symbol.
// The symbol the label is attached to is referred to as the label owner.
// Labels can be positioned relative to a given point on the owner symbol or
// they can be free-floating. Orientation properties describe how the label
// is positioned with respect to the owner symbol. If the label is free-
// floating, then orientation is disabled.
//
// The following properties are added to the component by this class:
//
// OD_PROP_ORIENTATION_ENABLED, OD_PROP_ORIENTATION, OD_PROP_LINEORIENTATION
//
//@base public | CODTextComponent
//
//@xref <t Component Property Identifiers>
//
class CODLabelComponent : public CODTextComponent
{
	DECLARE_SERIAL(CODLabelComponent)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODLabelComponent();
	//@cmember
	/* Constructor. */
	CODLabelComponent(CODSymbolComponent* pOwner);
	//@cmember
	/* Constructor. */
	CODLabelComponent(const OD_CONTROL_POINT ctlPoint);
	//@cmember
	/* Copy constructor. */
	CODLabelComponent(const CODLabelComponent& src);
	//@cmember
	/* Destructor. */
	virtual ~CODLabelComponent();

	//@cmember
	/* Creates the label component. */
	BOOL Create(CDC* pDC=NULL);

	//@cmember
	/* Assignment operator. */
	CODLabelComponent& operator=(const CODLabelComponent& src);

	//@cmember
	/* Create a duplicate copy of this object. */
	virtual CODComponent* Dup() const;

// Attributes
protected:
	//@cmember
	/* A pointer to the symbol which owns this label. */
	CODSymbolComponent* m_pOwner;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Owner reference methods

	//@cmember
	/* Get pointer to symbol that owns this port. */
	CODSymbolComponent* GetOwner();
	//@cmember
	/* Set pointer to symbol that owns this port. */
	void SetOwner(CODSymbolComponent* pOwner);

	/////////////////////////////////////////////////////////////////////////
	// Label orientation methods

	//@cmember
	/* Get orientation of the label with respect to its parent. */
	CODOrientationProperties* GetOrientation();
	//@cmember
	/* Set orientation of the label with respect to its parent. */
	void SetOrientation(CODOrientationProperties& pProperty);
	//@cmember
	/* Set orientation of the label with respect to its parent. */
	void SetOrientation(const OD_CONTROL_POINT ctlPoint);
	//@cmember
	/* Sets flag indicating if orientation is enabled. */
	void SetOrientationFlag(const BOOL bFlag);
	//@cmember
	/* Gets flag indicating if orientation is enabled. */
	BOOL GetOrientationFlag() const;
	//@cmember
	/* Updates the position of the label based on orientation. */
	virtual void UpdatePosition();
	//@cmember
	/* Moves label offsets relative to the control point. */
	virtual void OffsetLabel(const int nOffsetX, const int nOffsetY);

	/////////////////////////////////////////////////////////////////////////
	// Property methods

	// @cmember Set the specified property.
	virtual void SetProperty(CODProperty* pProperty);
	// @cmember Change the specified property.
	virtual BOOL ChangeProperty(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);

	/////////////////////////////////////////////////////////////////////////
	// Callbacks

	//@cmember
	/* Called by the framework when the component is added to a parent. */
	virtual void OnAdd(CODComponent* pParent);
	//@cmember
	/* Called by the framework when the component is removed from its parent. */
	virtual void OnRemove(CODComponent* pParent);
	//@cmember
	/* Called by the framework when the component changes position. */
	virtual void OnMove();

	/////////////////////////////////////////////////////////////////////////
	// Region and bounding rectangle methods

	//@cmember
	/* Update the region data and bounding rectangle based on current points, transforms, or any other criteria. */
	virtual CODRgn UpdateRgn(const BOOL bNotifyParents = FALSE);
	//@cmember
	/* Performs the work of updating the region of the component and its children.*/
	virtual const CODRgn& DoRgnUpdate();

	/////////////////////////////////////////////////////////////////////////
	// Grouping

	//@cmember
	/* Test to determine if this component can be included in the given group. */
	virtual BOOL GroupCompatible(CODComponentSet* pCompSet) const;

	/////////////////////////////////////////////////////////////////////////
	// Serialization

	//@cmember
	/* Serializes the label component. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Property Map
	SFL_PROPERTY_MAP(CODLabelComponent)

	/////////////////////////////////////////////////////////////////////////
	// Internal Helper functions.
private:
	bool RegisterProperties();

public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODLabelComponent inline methods

//@mfunc Get orientation of the label with respect to its parent.
//@syntax inline CODOrientationProperties* CODLabelComponent::GetOrientation()
//@syntax inline void CODLabelComponent::SetOrientation(CODOrientationProperties& pProperty)
//@rdesc void, or the orientation property object that specifies the label orientation.
//@parm CODOrientationProperties& | pProperty | Orientation property object.

inline CODOrientationProperties* CODLabelComponent::GetOrientation()
{
	return (CODOrientationProperties*) GetProperty(OD_PROP_ORIENTATION);
}

inline void CODLabelComponent::SetOrientation(CODOrientationProperties& pProperty)
{
	SetProperty(&pProperty);
}

//@mfunc Gets the symbol who owns this port.
//@rdesc A pointer to the owner.
inline CODSymbolComponent* CODLabelComponent::GetOwner()
{
	return m_pOwner;
}

//@mfunc Sets the symbol who owns this port.
//@rdesc void
//@parm A pointer to the new owner.
inline void CODLabelComponent::SetOwner(CODSymbolComponent* pOwner)
{
	m_pOwner = pOwner;
}

/////////////////////////////////////////////////////////////////////////////
// CODLabelComponent member variable descriptions

/////////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODLabelSet | An <c MvcSet_T> of <c CODLabelComponent> pointers.
typedef sfl::CCArray_T<CODLabelComponent*,CODLabelComponent*> CODLabelSet;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLABELCOMP_H__

/////////////////////////////////////////////////////////////////////////////
