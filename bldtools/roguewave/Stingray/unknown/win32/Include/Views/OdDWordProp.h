/////////////////////////////////////////////////////////////////////////////
//@doc CODDWordProperty
//@module OdDWordProp.h | Interface of the <c CODDWordProperty> class.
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
// <nl>Created: 02/99
// 
/////////////////////////////////////////////////////////////////////////////

#ifndef __ODDWORDPROP_H__
#define __ODDWORDPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODDWordProperty

//@class DWORD property class.
//@base public | CODProperty
class CODDWordProperty : public CODProperty
{
	DECLARE_SERIAL(CODDWordProperty)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODDWordProperty(int nId = OD_UNDEFINED);
	//@cmember
	/* Copy constructor. */
	CODDWordProperty(const CODDWordProperty& propDWord);
	//@cmember
	/* Destructor. */
	virtual ~CODDWordProperty();

// Attributes
protected:
	//@cmember
	/* DWORD value. */
	DWORD m_dwValue;

public:
	//@cmember
	/* Get value of the integer. */
	int GetValue() const;
	//@cmember
	/* Get the value of this property as a signed integer. */
	virtual void GetValue(int& nValue) const;
	//@cmember
	/* Get the value of this property as an unsigned integer. */
	virtual void GetValue(UINT& nValue) const;
	//@cmember
	/* Get the value of this property as a DWORD. */
	virtual void GetValue(DWORD& dwValue) const;
	//@cmember
	/* Get the value of this property as a string. */
	virtual void GetValue(CString& strValue) const;
	//@cmember
	/* Get the value of this property as a VARIANT. */
	virtual void GetValue(VARIANT& strValue) const;

	//@cmember
	/* Set the value of this property as a signed integer. */
	virtual void SetValue(const int nValue);
	//@cmember
	/* Set the value of this property as an unsigned integer. */
	virtual void SetValue(const UINT nValue);
	//@cmember
	/* Set the value of this property as a DWORD. */
	virtual void SetValue(const DWORD dwValue);
	//@cmember
	/* Set the value of this property as a string. */
	virtual void SetValue(const LPCTSTR lpszValue);
	//@cmember
	/* Set the value of this property as a VARIANT. */
	virtual void SetValue(const VARIANT& lpszValue);

// Operations
public:
	//@cmember
	/* Assign one integer property to another. */
	CODDWordProperty& operator=(const CODDWordProperty& propDWord);

	//@cmember
	/* Compare two integer properties for equality. */
	BOOL operator==(const CODDWordProperty propDWord) const;

	//@cmember
	/* Creates a copy of this integer property. */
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
// CODDWordProperty inline methods

inline int CODDWordProperty::GetValue() const
{ 
	return (int) m_dwValue;
}

inline void CODDWordProperty::GetValue(int& nValue) const
{
	nValue = (int) m_dwValue;
}

inline void CODDWordProperty::GetValue(UINT& nValue) const
{
	nValue = (UINT) m_dwValue;
}

inline void CODDWordProperty::GetValue(DWORD& dwValue) const
{
	dwValue = m_dwValue;
}

inline void CODDWordProperty::SetValue(const int nValue)
{
	m_dwValue = (UINT) nValue;
}

inline void CODDWordProperty::SetValue(const UINT nValue)
{
	m_dwValue = (UINT) nValue;
}

inline void CODDWordProperty::SetValue(const DWORD dwValue)
{
	m_dwValue = dwValue;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODDWordProperty::Dup()
{
	return new CODDWordProperty(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODDWordProperty member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODDWORDPROP_H__

/////////////////////////////////////////////////////////////////////////////
