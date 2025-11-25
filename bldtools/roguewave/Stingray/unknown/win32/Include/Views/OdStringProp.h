/////////////////////////////////////////////////////////////////////////////
//@doc CODStringProperty
//@module OdStringProp.h | Interface of the <c CODStringProperty> class.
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

#ifndef __ODSTRINGPROP_H__
#define __ODSTRINGPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODStringProperty

//@class String property class.
//@base public | CODProperty
class CODStringProperty : public CODProperty
{
	DECLARE_SERIAL(CODStringProperty)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODStringProperty(int nId = OD_UNDEFINED);
	//@cmember
	/* Copy constructor. */
	CODStringProperty(const CODStringProperty& propString);
	//@cmember
	/* Destructor. */
	virtual ~CODStringProperty();

// Attributes
protected:
	//@cmember
	/* String value. */
	CString m_strValue;

public:
	//@cmember
	/* Get value of the string. */
	CString GetValue() const;

	//@cmember
	/* Get the value of this property as a string. */
	virtual void GetValue(CString& strValue) const;
	/* Get the value of this property as a VARIANT. */
	virtual void GetValue(VARIANT& value) const;
	//@cmember
	/* Set the value of this property as a string. */
	virtual void SetValue(const LPCTSTR lpszValue);
	//@cmember
	/* Set the value of this property as a VARIANT. */
	virtual void SetValue(const VARIANT& vValue);

// Operations
public:
	//@cmember
	/* Assign one string property to another. */
	CODStringProperty& operator=(const CODStringProperty& propString);

	//@cmember
	/* Compare two string properties for equality. */
	BOOL operator==(const CODStringProperty propString) const;

	//@cmember
	/* Creates a copy of this string property. */
	virtual CODProperty* Dup();
	//@cmember
	/* Merges another set of properties with this one. */
	virtual void Merge(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);
	//@cmember
	/* Determines if this set of properties is equal to another. */
	virtual BOOL IsEqual(CODProperty* pProp);

	//@cmember
	/* Serializes the line properties. */
	virtual void Serialize(CArchive& ar);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODStringProperty inline methods

//@mfunc Get value of the string.
//@rdesc String value.
inline CString CODStringProperty::GetValue() const
{ 
	return m_strValue;
}

//@mfunc Get the value of this property as a string.
//@rdesc void
//@parm Reference to string object in which to store the value.
inline void CODStringProperty::GetValue(CString& strValue) const
{
	strValue = m_strValue;
}

//@mfunc Set the value of this property as a string.
//@rdesc void
//@parm Pointer to constant string representing the new value.
inline void CODStringProperty::SetValue(const LPCTSTR lpszValue)
{
	m_strValue = lpszValue;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODStringProperty::Dup()
{
	return new CODStringProperty(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODStringProperty member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODSTRINGPROP_H__

/////////////////////////////////////////////////////////////////////////////
