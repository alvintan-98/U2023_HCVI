/////////////////////////////////////////////////////////////////////////////
//@doc CODOrientationProperties
//@module OdOrientationProp.h | Interface of the <c CODOrientationProperties> class.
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
// <nl>Created: 03/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODORIENTATIONPROP_H__
#define __ODORIENTATIONPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#include <Foundation\Properties\PropContainer.h>

/////////////////////////////////////////////////////////////////////////////
// Orientation change flags

//@topic Orientation Properties Change Flags | Different aspects of the Orientation 
// properties that can be changed individually.
//@flag OD_CHANGE_ORIENTATION_CTLPOINT | Change the orientation control point.
#define OD_CHANGE_ORIENTATION_CTLPOINT   0x0001
//@flag OD_CHANGE_ORIENTATION_SPACING | Change the orientation spacing.
#define OD_CHANGE_ORIENTATION_SPACING    0x0002

/////////////////////////////////////////////////////////////////////////////
// Orientation property IDs

//@topic Orientation Property Identifiers | Identify the properties
// contained by <c CODOrientationProperties> objects. The CODOrientationProperties
// class is a property container for these sub-properties. These property
// identifiers are unique within an orientation properties container. These
// identifiers are used in conjunction with the <c IODPropertyContainer>
// interface implemented by the orientation property container.
//@flag OD_ORIENTATION_CTLPOINT | Identifier for the control point property.
#define OD_ORIENTATION_CTLPOINT       1
//@flag OD_ORIENTATION_HORZSPACING | Identifier for the horizontal spacing property.
#define OD_ORIENTATION_HORZSPACING    2
//@flag OD_ORIENTATION_VERTSPACING | Identifier for the vertical spacing property.
#define OD_ORIENTATION_VERTSPACING    3

/////////////////////////////////////////////////////////////////////////////
// Orientation defaults

//@const Default orientation control point: Center
const OD_CONTROL_POINT odg_nDefaultControlPoint = OD_CENTER;
//@const Default horizontal orientation spacing: 0
const int odg_nDefaultHorizSpacing = 0;
//@const Default vertical orientation spacing: 0
const int odg_nDefaultVertSpacing = 0;

/////////////////////////////////////////////////////////////////////////////
// CODOrientationProperties
//
//@class Determines the orientation of a label or component in relation to
// its container. The orientation is defined by an OD_CONTROL_POINT value
// that indicates a location in the container object. Horizontal and vertical
// offset values can also be specified.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by orientation property objects
// has a unique identifier (see <t Orientation Property Identifiers>) for
// getting and setting each value. There are also methods to directly set
// each property.
//
//@base public | CODProperty
//@base public | CPropertyContainer<lt>IODPropertyContainer, sfl::CPropertyAccessor<lt>CODOrientationProperties<gt> <gt>
//
class CODOrientationProperties : public CODProperty, 
	public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyAccessor<CODOrientationProperties> >
{
	DECLARE_SERIAL(CODOrientationProperties)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODOrientationProperties(int nId = OD_PROP_ORIENTATION);
	//@cmember
	/* Copy constructor. */
	CODOrientationProperties(const CODOrientationProperties& propOrientation);
	//@cmember
	/* Destructor. */
	virtual ~CODOrientationProperties();

// Attributes
protected:
	//@cmember
	/* Position with respect to container. */
	OD_CONTROL_POINT m_ctlPoint;

	//@cmember
	/* Horizontal spacing between container control point and component. */
	int m_nHorzSpacing;

	//@cmember
	/* Vertical spacing between container control point and component. */
	int m_nVertSpacing;

public:
	//@cmember
	/* Gets the control point that defines the orientation value. */
	OD_CONTROL_POINT GetControlPoint() const;

	//@cmember
	/* Sets the control point that defines the orientation value. */
	void SetControlPoint(const OD_CONTROL_POINT ctlPoint);

	//@cmember
	/* Gets the horizontal spacing between container control point and component. */
	int GetHorizontalSpacing() const;

	//@cmember
	/* Sets the horizontal spacing between container control point and component. */
	void SetHorizontalSpacing(const int nHorzSpacing);

	//@cmember
	/* Gets the vertical spacing between container control point and component. */
	int GetVerticalSpacing() const;

	//@cmember
	/* Sets the vertical spacing between container control point and component. */
	void SetVerticalSpacing(const int nVertSpacing);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Assigns another property to this property. */
	CODOrientationProperties& operator=(const CODOrientationProperties& propOrientation);

	//@cmember
	/* Compares two orientation properties. */
	BOOL operator==(const CODOrientationProperties propOrientation) const;

	//@cmember
	/* Makes a copy of this properties object. */
	virtual CODProperty* Dup();
	//@cmember
	/* Merges another set of properties with this one. */
	virtual void Merge(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);
	//@cmember
	/* Determines if another set of properties is equal to this one. */
	virtual BOOL IsEqual(CODProperty* pProp);

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODOrientationProperties)
		GUID_ENTRY(IODPropertyContainer)
		GUID_ENTRY(sfl::IPropertyContainer)
		GUID_CHAIN_ENTRY(CODProperty)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release();

	/////////////////////////////////////////////////////////////////////////
	// IODPropertyContainer interface

	//@cmember
	/* Gets the value of the given string property. */
	virtual BOOL GetValue(const int nPropId, CString& strValue) const;
	//@cmember
	/* Gets the value of the given integer property. */
	virtual BOOL GetValue(const int nPropId, int& nValue) const;
	//@cmember
	/* Gets the value of the given unsigned integer property. */
	virtual BOOL GetValue(const int nPropId, UINT& nValue) const;
	//@cmember
	/* Gets the value of the given DWORD property. */
	virtual BOOL GetValue(const int nPropId, DWORD& dwValue) const;
	//@cmember
	/* Gets the value of the given float property. */
	virtual BOOL GetValue(const int nPropId, float& fValue) const;

	//@cmember
	/* Sets the value of the given string property. */
	virtual BOOL SetValue(const int nPropId, LPCTSTR lpszValue);
	//@cmember
	/* Sets the value of the given integer property. */
	virtual BOOL SetValue(const int nPropId, const int nValue);
	//@cmember
	/* Sets the value of the given unsigned integer property. */
	virtual BOOL SetValue(const int nPropId, const UINT nValue);
	//@cmember
	/* Sets the value of the given unsigned DWORD property. */
	virtual BOOL SetValue(const int nPropId, const DWORD dwValue);
	//@cmember
	/* Sets the value of the given float property. */
	virtual BOOL SetValue(const int nPropId, const float fValue);

	//@cmember
	/* Serializes the orientation properties. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
private:

	/* Registers the orientation property meta-data. */
	bool RegisterProperties();
	/* Gets control point orientation property as an integer. */
	int GetCtrlPtEx() const;
	/* Sets control point orientation property using an integer. */
	void SetCtrlPtEx(const int ctrlPt);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODOrientationProperties inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODOrientationProperties::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODOrientationProperties::Release()
{
	return CODProperty::Release();
}

//@mfunc Gets the control point that defines the orientation value.
//@rdesc A control point value that defines the orientation.
inline OD_CONTROL_POINT CODOrientationProperties::GetControlPoint() const
{ 
	return m_ctlPoint; 
}

//@mfunc Sets the control point that defines the orientation value.
//@rdesc void
//@parm A control point value that defines the orientation.
inline void CODOrientationProperties::SetControlPoint(const OD_CONTROL_POINT ctlPoint) 
{ 
	m_ctlPoint = ctlPoint; 
}

//@mfunc Gets the horizontal spacing between container control point and component.
//@rdesc Spacing value.
inline int CODOrientationProperties::GetHorizontalSpacing() const
{
	return m_nHorzSpacing;
}

//@mfunc Sets the horizontal spacing between container control point and component.
//@rdesc void
//@parm Spacing value.
inline void CODOrientationProperties::SetHorizontalSpacing(const int nHorzSpacing)
{
	m_nHorzSpacing = nHorzSpacing;
}

//@mfunc Gets the vertical spacing between container control point and component.
//@rdesc Spacing value.
inline int CODOrientationProperties::GetVerticalSpacing() const
{
	return m_nVertSpacing;
}

//@mfunc Sets the vertical spacing between container control point and component.
//@rdesc void
//@parm Spacing value.
inline void CODOrientationProperties::SetVerticalSpacing(const int nVertSpacing)
{
	m_nVertSpacing = nVertSpacing;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODOrientationProperties::Dup()
{
	return new CODOrientationProperties(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODOrientationProperties member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODORIENTATIONPROP_H__

/////////////////////////////////////////////////////////////////////////////
