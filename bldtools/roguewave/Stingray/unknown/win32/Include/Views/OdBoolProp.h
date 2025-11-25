/////////////////////////////////////////////////////////////////////////////
//@doc CODBoolProperty
//@module OdBoolProp.h | Interface of the <c CODBoolProperty> class.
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

#ifndef __ODBOOLPROP_H__
#define __ODBOOLPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODBoolProperty

//@class Boolean property class.
//@base public | CODProperty
class CODBoolProperty : public CODProperty
{
	DECLARE_SERIAL(CODBoolProperty)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODBoolProperty(int nId = OD_UNDEFINED);
	//@cmember
	/* Copy constructor. */
	CODBoolProperty(const CODBoolProperty& propBool);
	//@cmember
	/* Destructor. */
	virtual ~CODBoolProperty();

// Attributes
protected:
	//@cmember
	/* Boolean value. */
	BOOL m_bValue;

public:
	//@cmember
	/* Get value of the boolean. */
	BOOL GetValue() const;

	//@cmember
	/* Get the value of this property as a signed integer. */
	virtual void GetValue(int& nValue) const;
	//@cmember
	/* Get the value of this property as an unsigned integer. */
	virtual void GetValue(UINT& nValue) const;
	//@cmember
	/* Get the value of this property as a string. */
	virtual void GetValue(CString& strValue) const;
	//@cmember
	/* Get the value of this property as a VARIANT. */
	virtual void GetValue(VARIANT& value) const;

	//@cmember
	/* Set the value of this property as a signed integer. */
	virtual void SetValue(const int nValue);
	//@cmember
	/* Set the value of this property as an unsigned integer. */
	virtual void SetValue(const UINT nValue);
	//@cmember
	/* Set the value of this property as a string. */
	virtual void SetValue(const LPCTSTR lpszValue);
	//@cmember
	/* Set the value of this property as a VARIANT. */
	virtual void SetValue(const VARIANT& value);

// Operations
public:
	//@cmember
	/* Assign one boolean property to another. */
	CODBoolProperty& operator=(const CODBoolProperty& propBool);

	//@cmember
	/* Compare two boolean properties for equality. */
	BOOL operator==(const CODBoolProperty propBool) const;

	//@cmember
	/* Creates a copy of this boolean property. */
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
// CODBoolProperty inline methods

inline BOOL CODBoolProperty::GetValue() const
{ 
	return m_bValue;
}

inline void CODBoolProperty::GetValue(int& nValue) const
{
	nValue = m_bValue;
}

inline void CODBoolProperty::GetValue(UINT& nValue) const
{
	nValue = m_bValue;
}

inline void CODBoolProperty::SetValue(const int nValue)
{
	m_bValue = nValue;
}

inline void CODBoolProperty::SetValue(const UINT nValue)
{
	m_bValue = nValue;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODBoolProperty::Dup()
{
	return new CODBoolProperty(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODBoolProperty member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODBOOLPROP_H__

/////////////////////////////////////////////////////////////////////////////
