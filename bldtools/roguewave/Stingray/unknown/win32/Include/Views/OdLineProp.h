/////////////////////////////////////////////////////////////////////////////
//@doc CODLineProperties
//@module OdLineProp.h | Interface of the <c CODLineProperties> class.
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
#ifndef __ODLINEPROP_H__
#define __ODLINEPROP_H__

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
// Line change flags

//@topic Line Properties Change Flags | Different aspects of the line 
// properties that can be changed individually.
//@flag OD_CHANGE_LINE_COLOR | Change the line color.
#define OD_CHANGE_LINE_COLOR 0x0001
//@flag OD_CHANGE_LINE_TRANSPARENT | Change the line transparency.
#define OD_CHANGE_LINE_TRANSPARENT 0x0002
//@flag OD_CHANGE_LINE_WIDTH | Change the line width.
#define OD_CHANGE_LINE_WIDTH 0x0004
//@flag OD_CHANGE_LINE_STYLE | Change the line style.
#define OD_CHANGE_LINE_STYLE 0x0008

/////////////////////////////////////////////////////////////////////////////
// Line property IDs

//@topic Line Property Identifiers | Identify the properties contained by
// <c CODLineProperties> objects. The CODLineProperties class is a property
// container for these sub-properties. These property identifiers are
// unique within a line properties container. These identifiers are used
// in conjunction with the <c IODPropertyContainer> interface implemented
// by the line property container.
//@flag OD_LINE_COLOR | Identifier for the line color property.
#define OD_LINE_COLOR         1
//@flag OD_LINE_TRANSPARENT | Identifier for the transparency flag property.
#define OD_LINE_TRANSPARENT   2
//@flag OD_LINE_WIDTH | Identifier for the line width property.
#define OD_LINE_WIDTH         3
//@flag OD_LINE_STYLE | Identifier for the line style property.
#define OD_LINE_STYLE         4

/////////////////////////////////////////////////////////////////////////////
// Line defaults

//@const Default line color: Black 
const COLORREF odg_crDefaultLineColor = RGB(0,0,0);
//@const Default line transparency: FALSE
const BOOL odg_bDefaultLineTransparent = FALSE;
//@const Default line width: 1
const int odg_nDefaultLineWidth = 1;
//@const Default line style: solid
const int odg_nDefaultLineStyle = PS_SOLID;

/////////////////////////////////////////////////////////////////////////////
// CODLineProperties

//@class A collection of properties that define how the lines will be drawn 
// for a component.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by line property objects has a
// unique identifier (see <t Line Property Identifiers>) for getting and
// setting each value. There are also methods to directly set each property.
//
//@base public | CODProperty
//@base public | CPropertyContainer<lt>IODPropertyContainer, sfl::CPropertyAccessor<lt>CODLineProperties<gt> <gt>
//
class CODLineProperties : public CODProperty, 
	public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyAccessor<CODLineProperties> >
{
	DECLARE_SERIAL(CODLineProperties)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODLineProperties(int nId = OD_PROP_LINE);
	//@cmember
	/* Copy constructor. */
	CODLineProperties(const CODLineProperties& propLine);
	//@cmember
	/* Destructor. */
	virtual ~CODLineProperties();

// Attributes
protected:
	//@cmember
	/* The line color. */
	COLORREF m_crColor;
	//@cmember
	/* TRUE if the line is transparent. */
	BOOL m_bTransparent;
	//@cmember
	/* The line width in points. */
	int m_nPointSize;
	//@cmember
	/* The line width in logical units. */
	int m_nWidth;
	//@cmember
	/* The line style. */
	int m_nStyle;
	//@cmember
	/* Cached GDI pen. */
	CPen* m_pPen;

public:
	//@cmember
	/* Gets the line color. */
	COLORREF GetColor() const;
	//@cmember
	/* Sets the line color. */
	void SetColor(const COLORREF crColor);

	//@cmember
	/* Gets the transparent setting. */
	BOOL GetTransparent() const;
	//@cmember
	/* Sets the transparency. */
	void SetTransparent(const BOOL bTransparent);

	//@cmember
	/* Gets the point size of the font. */
	int GetPointSize() const;
	//@cmember
	/* Sets the point size of the font. */
	void SetPointSize(const int nPointSize, CDC* pDC = NULL);

	//@cmember
	/* Gets the line width. */
	int GetWidth() const;
	//@cmember
	/* Sets the line width. */
	void SetWidth(const int nWidth, CDC* pDC = NULL);

	//@cmember
	/* Gets the line style. */
	int GetStyle() const;
	//@cmember
	/* Sets the line style. */
	void SetStyle(const int nPenStyle);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Sets this set of line properties equal to another. */
	CODLineProperties& operator=(const CODLineProperties& propLine);

	//@cmember
	/* Determines if another set of line properties is equal to this one. */
	BOOL operator==(const CODLineProperties propLine) const;

	//@cmember
	/* Creates a GDI pen object. The caller is responsible for freeing this memory!*/
	CPen* CreatePen(CDC* pDC = NULL) const;

	//@cmember
	/* Returns a pointer to the cached GDI pen object. */
	CPen* GetPen(CDC* pDC = NULL);

	//@cmember
	/* Releases the cached pen object. */
	void ReleasePen();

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

	BEGIN_GUID_MAP(CODLineProperties)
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
	/* Serializes the line properties. */
	virtual void Serialize(CArchive& ar);

	/////////////////////////////////////////////////////////////////////////
	// Internal helper functions subject to change.
private:
	/* Registers the line property meta-data. */
	bool RegisterProperties();
	/* Additional mutator for use with CPropertyAccessor */
	void SetWidthEx(const int nWidth);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODLineProperties inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODLineProperties::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODLineProperties::Release()
{
	return CODProperty::Release();
}

//@mfunc Gets the line color.
//@rdesc The color.
inline COLORREF CODLineProperties::GetColor() const
{
	return m_crColor;
}

//@mfunc Gets the transparent setting.
//@rdesc Non-zero if the line is transparent.
inline BOOL CODLineProperties::GetTransparent() const
{
	return m_bTransparent;
}

//@mfunc Sets whether the line is transparent or not.
//@rdesc void
//@parm Zero (FALSE) to draw the line; non-zero to not draw it.
inline void CODLineProperties::SetTransparent(const BOOL bTransparent)
{
	ReleasePen();
	m_bTransparent = bTransparent;
}

//@mfunc Gets the line width in points.
//@rdesc Line width in points.
inline int CODLineProperties::GetPointSize() const
{
	return m_nPointSize;
}

//@mfunc Gets the line width.
//@rdesc The line width in logical units. This could be 0.
inline int CODLineProperties::GetWidth() const
{
	return m_nWidth;
}

//@mfunc Gets the line style.
//@rdesc One of these values:
//@flag PS_SOLID | Solid line.
//@flag PS_DASH | Dashed line.
//@flag PS_DOT | Dotted line.
//@flag PS_DASHDOT | Alternating dashes and dots.
//@flag PS_DASHDOTDOT | Alternating dashes and double dots.
inline int CODLineProperties::GetStyle() const
{
	return m_nStyle;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODLineProperties::Dup()
{
	return new CODLineProperties(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODLineProperties member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODLINEPROP_H__

/////////////////////////////////////////////////////////////////////////////
