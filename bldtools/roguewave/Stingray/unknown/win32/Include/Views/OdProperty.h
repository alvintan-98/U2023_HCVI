/////////////////////////////////////////////////////////////////////////////
//@doc CODProperty
//@module OdProperty.h | Interface of the <c CODProperty> class.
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
// <nl>Created: 01/98
// 
/////////////////////////////////////////////////////////////////////////////
#pragma once
#ifndef __ODPROPERTY_H__
#define __ODPROPERTY_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

#ifndef __ODEXCEPTION_H__
#include "Views\OdException.h"
#endif


#include <Foundation\Properties\PropIface.h>

/////////////////////////////////////////////////////////////////////////////
// Property change flags

//@topic Property Change Flags | Indicates which individual values can be 
// changed in a property object.  Each property object will have a different
// set of change flags. 
//@flag OD_CHANGE_ALL | Change all of the values in the property.
#define OD_CHANGE_ALL 0xFFFF

class CODProperty;   // forward reference

///////////////////////////////////////////////////////////////////////////
// Set definitions

//@type CODPropertySet | An <c CCArray_T> of <c CODProperty> pointers.
typedef sfl::CCArray_T<CODProperty*,CODProperty*> CODPropertySet;

//@type CODPropertyIterator | An <c Iterator_T> for <c CODProperty> collections.
typedef sfl::Iterator_T<CODProperty*> CODPropertyIterator;

/////////////////////////////////////////////////////////////////////////////
// CODProperty
//
//@class This is the base class for all property objects.
//
// Properties consist of an integer identifier and one or more values.
// Properties provide a flexible way to extend the attributes of an object
// at run-time, without the need to add statically compiled data members.
// Because all properties are derived from this common base class, they
// can be treated uniformally through this interface. Derived property
// classes implement the versions of <mf CODProperty::GetValue> and
// <mf CODProperty::SetValue> that are applicable to the type of
// property. If a derived class does not implement a particular version
// of GetValue and SetValue, the base class implementation throws an
// exception.
//
// Properties support reference counting through the IODObject interface.
//
//@base public | CObject
//@base public | IODObject
//
class CODProperty : public CObject, public IODObject
{
	DECLARE_SERIAL(CODProperty)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODProperty(int nId = OD_UNDEFINED);
	//@cmember
	/* Copy constructor. */
	CODProperty(const CODProperty& prop);
	//@cmember
	/* Destructor. */
	virtual ~CODProperty();

// Attributes
protected:
	//@cmember
	/* Integer code representing the property identifier. */
	int m_nId;

	//@cmember
	/* Reference count value. */
	ULONG m_ulRefCount;

// Operations
public:

	/////////////////////////////////////////////////////////////////////////
	// Identification

	//@cmember
	/* Returns the property identifier code. */
	int GetId() const;
	//@cmember
	/* Sets the property identifier code. */
	void SetId(const int nId);
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	/////////////////////////////////////////////////////////////////////////
	// IODObject interface

	BEGIN_GUID_MAP(CODProperty)
		GUID_ENTRY(sfl::IQueryGuid)
		GUID_ENTRY(sfl::IRefCount)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	ULONG STDMETHODCALLTYPE AddRef();
	//@cmember
	/* Release a reference to this object. */
	ULONG STDMETHODCALLTYPE Release();

	//@cmember
	/* Returns the property object reference count. */
	ULONG GetRefCount() const;

	//@cmember
	/* Creates and returns a duplicate property object. */
	virtual CODProperty* Dup();
	//@cmember
	/* Merges the properties in the passed object with the current using the provided change flags. */
	virtual void Merge(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);

	//@cmember
	/* Returns non-zero if the passed property object has the same identifier. */
	virtual BOOL IsEqual(CODProperty* pProp);

	//@cmember
	/* Get the value of this property as a string. */
	virtual void GetAsString(CString& strValue) const;
	//@cmember
	/* Set the value of this property as a string. */
	virtual void SetAsString(const LPCTSTR lpszValue);

	//@cmember
	/* Get the value of this property as a string. */
	virtual void GetValue(CString& strValue) const;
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
	/* Get the value of this property as a float. */
	virtual void GetValue(float& fValue) const;
	//@cmember
	/* Get the value of this property as a VARIANT. */
	virtual void GetValue(VARIANT& value) const;

	//@cmember
	/* Set the value of this property as a string. */
	virtual void SetValue(const LPCTSTR lpszValue);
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
	/* Set the value of this property as a float. */
	virtual void SetValue(const float fValue);
	//@cmember
	/* Set the value of this property as a VARIANT. */
	virtual void SetValue(const VARIANT& value);

	//@cmember
	/* Serializes the property. */
	virtual void Serialize(CArchive& ar);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODProperty inline methods

//@mfunc Returns the property identifier code.
//@rdesc The property identifier code.
inline int CODProperty::GetId() const
{
	return m_nId;
}

//@mfunc Sets the property identifier code.
//@rdesc void
//@parm The property identifier code.
inline void CODProperty::SetId(const int nId)
{
	m_nId = nId;
}

//@mfunc Compare the property identifier with another identifier.
//@rdesc BOOL
//@parm Property identifier to compare to.
//@comm Tests the given identifier for equality with the ID
// belonging to this object.
inline BOOL CODProperty::CompareId(const int nId) const
{
	return (m_nId == nId);
}

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODProperty::AddRef()
{
	return ++m_ulRefCount;
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODProperty::Release()
{
	ULONG ulRefCount = --m_ulRefCount;
	if (m_ulRefCount == 0)
		delete this;
	return ulRefCount;
}

//@mfunc Returns the property object's reference count.
//@rdesc The reference count.
inline ULONG CODProperty::GetRefCount() const
{
	return m_ulRefCount;
}

//@mfunc Get the value of this property as a string.
//@rdesc void
//@parm Reference to string object in which to store the value.
inline void CODProperty::GetAsString(CString& strValue) const
{
	GetValue(strValue);
}

//@mfunc Set the value of this property as a string.
//@rdesc void
//@parm Pointer to constant string representing the new value.
inline void CODProperty::SetAsString(const LPCTSTR lpszValue)
{
	SetValue(lpszValue);
}

//@mfunc | CODProperty | GetValue | Get the value of this property.
//
//@syntax void CODProperty::GetValue(CString& strValue) const
//@syntax void CODProperty::GetValue(int& nValue) const
//@syntax void CODProperty::GetValue(UINT& nValue) const
//@syntax void CODProperty::GetValue(DWORD& dwValue) const
//@syntax void CODProperty::GetValue(float& fValue) const
//
//@parm CString& | strValue | Reference to string object in which to store the value.
//@parm int& | nValue | Reference to int object in which to store the value.
//@parm UINT& | nValue | Reference to UINT object in which to store the value.
//@parm DWORD& | dwValue | Reference to DWORD object in which to store the value.
//@parm float& | fValue | Reference to float object in which to store the value.
//
//@comm Each overloaded version of this function provides an interface
// to retrieve the value of the property as a different data type. The CODProperty
// class provides a default implementation for all of these methods that throws a
// <c CODPropertyConversionException> exception. It is the responsibility of derived
// property classes to override the versions of this method they support conversions
// for.

inline void CODProperty::GetValue(CString& strValue) const
{
	strValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::GetValue(int& nValue) const
{
	nValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::GetValue(UINT& nValue) const
{
	nValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::GetValue(DWORD& dwValue) const
{
	dwValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::GetValue(float& fValue) const
{
	fValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::GetValue(VARIANT& val) const
{
	val; // unused
	throw new CODPropertyConversionException();
}

//@mfunc | CODProperty | SetValue | Set the value of this property.
//
//@syntax void CODProperty::SetValue(const LPCTSTR lpszValue)
//@syntax void CODProperty::SetValue(const int nValue)
//@syntax void CODProperty::SetValue(const UINT nValue)
//@syntax void CODProperty::SetValue(const DWORD dwValue)
//@syntax void CODProperty::SetValue(const float fValue)
//
//@parm const LPCTSTR | lpszValue | String containing new value to assign to property.
//@parm const int | nValue | Integer containing new value to assign to property.
//@parm const UINT | nValue | Unsigned integer containing new value to assign to property.
//@parm const DWORD | dwValue | DWORD containing new value to assign to property.
//@parm const float | fValue | Float containing new value to assign to property.
//
//@comm Each overloaded version of this function provides an interface
// to assign a different data type value to the property. The CODProperty class
// provides a default implementation for all of these methods that throws a
// <c CODPropertyConversionException> exception. It is the responsibility of derived
// property classes to override the versions of this method they support conversions
// for.

inline void CODProperty::SetValue(const LPCTSTR lpszValue)
{
	lpszValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::SetValue(const int nValue)
{
	nValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::SetValue(const UINT nValue)
{
	nValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::SetValue(const DWORD dwValue)
{
	dwValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::SetValue(const float fValue)
{
	fValue; // unused
	throw new CODPropertyConversionException();
}

inline void CODProperty::SetValue(const VARIANT& val)
{
	val; // unused
	throw new CODPropertyConversionException();
}

/////////////////////////////////////////////////////////////////////////////
// IODPropertyContainer
//
//@class The property container interface provides methods for getting
// and settings the value of properties. All properties are identified
// by an integer value that is unique within the container.
//
//@base public | IODObject
//
class IODPropertyContainer : public sfl::IPropertyContainer
{
public:
	//@cmember
	/* Gets the value of the given string property. */
	virtual BOOL GetValue(const int nPropId, CString& strValue) const = 0;
	//@cmember
	/* Gets the value of the given integer property. */
	virtual BOOL GetValue(const int nPropId, int& nValue) const = 0;
	//@cmember
	/* Gets the value of the given unsigned integer property. */
	virtual BOOL GetValue(const int nPropId, UINT& nValue) const = 0;
	//@cmember
	/* Gets the value of the given DWORD property. */
	virtual BOOL GetValue(const int nPropId, DWORD& dwValue) const = 0;
	//@cmember
	/* Gets the value of the given float property. */
	virtual BOOL GetValue(const int nPropId, float& fValue) const = 0;

	//@cmember
	/* Sets the value of the given string property. */
	virtual BOOL SetValue(const int nPropId, LPCTSTR lpszValue) = 0;
	//@cmember
	/* Sets the value of the given integer property. */
	virtual BOOL SetValue(const int nPropId, const int nValue) = 0;
	//@cmember
	/* Sets the value of the given unsigned integer property. */
	virtual BOOL SetValue(const int nPropId, const UINT nValue) = 0;
	//@cmember
	/* Sets the value of the given unsigned DWORD property. */
	virtual BOOL SetValue(const int nPropId, const DWORD dwValue) = 0;
	//@cmember
	/* Sets the value of the given float property. */
	virtual BOOL SetValue(const int nPropId, const float fValue) = 0;
};

class __declspec(uuid("F2610FA0-295C-11d2-B329-006008AFE059")) IODPropertyContainer;

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODPROPERTY_H__

/////////////////////////////////////////////////////////////////////////////
