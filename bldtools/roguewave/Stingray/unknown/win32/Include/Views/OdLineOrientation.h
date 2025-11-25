/////////////////////////////////////////////////////////////////////////////
//@doc CODLineOrientation
//@module OdLineOrientation.h | Interface of the <c CODLineOrientation> class.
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
// <nl>Created: 07/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODLINEORIENTATION_H__
#define __ODLINEORIENTATION_H__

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
// Line Orientation property IDs

//@topic Line Orientation Property Identifiers | Identify the properties
// contained by <c CODLineOrientation> objects. The CODLineOrientation class
// is a property container for these sub-properties. These property
// identifiers are unique within a line orientation properties container.
// These identifiers are used in conjunction with the <c IODPropertyContainer>
// interface implemented by the line orientation property container.
//@flag OD_LINEORIENTATION_PCTALONG | Identifier for the percentage along property.
#define OD_LINEORIENTATION_PCTALONG      1
//@flag OD_LINEORIENTATION_ANCHOR | Identifier for the anchor point property.
#define OD_LINEORIENTATION_ANCHOR        2
//@flag OD_LINEORIENTATION_DISTANCE | Identifier for the line distance property.
#define OD_LINEORIENTATION_DISTANCE      3

/////////////////////////////////////////////////////////////////////////////
// CODLineOrientation
//
//@class Determines the orientation of an object in relation to a line. This
// class is used to orient labels and other components along a given line.
// The orientation consists of a percentage along the given line, an anchor
// point, and a distance value. The percentage along value is used to calculate
// a position on the line based a percentage of the line length. The anchor
// point is an OD_CONTROL_POINT value that indicates the point on the
// label or component that should coincide with the calculated point on the
// line. The distance value is a distance in logical units away from the line
// to offset the final calculated point. This is a distance along an imaginary
// perpendicular bisecting line.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by line orientation property
// objects has a unique identifier (see <t Line Orientation Property Identifiers>)
// for getting and setting each value. There are also methods to directly set
// each property.
//
//@base public | CODProperty
//@base public | CPropertyContainer<lt>IODPropertyContainer, sfl::CPropertyAccessor<lt>CODLineOrientation<gt> <gt>
//
class CODLineOrientation : public CODProperty,
	public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyAccessor<CODLineOrientation> >
{
	DECLARE_SERIAL(CODLineOrientation)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODLineOrientation(int nId = OD_PROP_LINEORIENTATION);
	//@cmember
	/* Copy constructor. */
	CODLineOrientation(const CODLineOrientation& propOrientation);
	//@cmember
	/* Destructor. */
	virtual ~CODLineOrientation();

// Attributes
protected:
	//@cmember
	/* Percent along the line. */
	int m_nPctAlong;
	//@cmember
	/* Anchor point. */
	OD_CONTROL_POINT m_anchorPt;
	//@cmember
	/* Distance from line in logical units. */
	int m_nLineDistance;

public:
	//@cmember
	/* Gets the percentage along the line. */
	int GetPercentAlong() const;
	//@cmember
	/* Sets the percentage along the line. */
	void SetPercentAlong(const int nPctAlong);

	//@cmember
	/* Get the anchor point. */
	OD_CONTROL_POINT GetAnchor() const;
	//@cmember
	/* Sets the anchor point. */
	void SetAnchor(const OD_CONTROL_POINT anchorPt);

	//@cmember
	/* Gets the distance from line in logical units. */
	int GetLineDistance() const;
	//@cmember
	/* Sets the distance from line in logical units. */
	void SetLineDistance(const int nLineDistance);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Assigns another property to this property. */
	CODLineOrientation& operator=(const CODLineOrientation& propOrientation);

	//@cmember
	/* Compares two orientation properties. */
	BOOL operator==(const CODLineOrientation propOrientation) const;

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

	/* Registers the line orientation property meta-data. */
	bool RegisterProperties();
	int GetAnchorEx () const;
	void SetAnchorEx (const int anchor);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODLineOrientation inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODLineOrientation::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODLineOrientation::Release()
{
	return CODProperty::Release();
}

//@mfunc Gets the percentage along the line.
//@rdesc Percent value.
inline int CODLineOrientation::GetPercentAlong() const
{
	return m_nPctAlong;
}

//@mfunc Sets the percentage along the line.
//@rdesc void
//@parm Percent value.
inline void CODLineOrientation::SetPercentAlong(const int nPctAlong)
{
	m_nPctAlong = nPctAlong;
}

//@mfunc Get the anchor point.
//@rdesc A control point value that defines the orientation.
inline OD_CONTROL_POINT CODLineOrientation::GetAnchor() const
{ 
	return m_anchorPt; 
}

//@mfunc Get the anchor point.
//@rdesc void
//@parm A control point value that defines the orientation.
inline void CODLineOrientation::SetAnchor(const OD_CONTROL_POINT anchorPt) 
{ 
	m_anchorPt = anchorPt; 
}

//@mfunc Gets the distance from line in logical units.
//@rdesc Offset in logical units from line.
//@comm The offset value is a distance along an imaginary perpendicular
// line that runs through the line at the point determined by the percentage
// along value.
inline int CODLineOrientation::GetLineDistance() const
{
	return m_nLineDistance;
}

//@mfunc Sets the distance from line in logical units.
//@rdesc void
//@parm Offset in logical units from line.
//@comm The offset value is a distance along an imaginary perpendicular
// line that runs through the line at the point determined by the percentage
// along value.
inline void CODLineOrientation::SetLineDistance(const int nLineDistance)
{
	m_nLineDistance = nLineDistance;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODLineOrientation::Dup()
{
	return new CODLineOrientation(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODLineOrientation member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINEORIENTATION_H__

/////////////////////////////////////////////////////////////////////////////
