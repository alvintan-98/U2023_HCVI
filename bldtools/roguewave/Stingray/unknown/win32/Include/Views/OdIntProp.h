/////////////////////////////////////////////////////////////////////////////
//@doc CODIntProperty
//@module OdIntProp.h | Interface of the <c CODIntProperty> class.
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

#ifndef __ODINTPROP_H__
#define __ODINTPROP_H__

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// CODIntProperty
//
//@class This class encapsulates an int value as a property object.
//
//@base public | CODProperty
//
class CODIntProperty : public CODProperty
{
	DECLARE_SERIAL(CODIntProperty)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODIntProperty(int nId = OD_UNDEFINED);
	//@cmember
	/* Copy constructor. */
	CODIntProperty(const CODIntProperty& propInt);
	//@cmember
	/* Destructor. */
	virtual ~CODIntProperty();

// Attributes
protected:
	//@cmember
	/* Integer value. */
	int m_nValue;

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
	/* Assign one integer property to another. */
	CODIntProperty& operator=(const CODIntProperty& propInt);

	//@cmember
	/* Compare two integer properties for equality. */
	BOOL operator==(const CODIntProperty propInt) const;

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

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODINTPROP_H__

/////////////////////////////////////////////////////////////////////////////
