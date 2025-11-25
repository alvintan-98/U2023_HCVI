/////////////////////////////////////////////////////////////////////////////
//@doc CODFillProperties
//@module OdFillProp.h | Interface of the <c CODFillProperties> class.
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

#ifndef __ODFILLPROP_H__
#define __ODFILLPROP_H__

#include <Foundation\Properties\PropContainer.h>

// OV Extension DLL
// Initialize declaration context
#ifdef _OVDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA OV_DATAEXT
#endif // _OVDLL

/////////////////////////////////////////////////////////////////////////////
// Fill change flags

//@topic Fill Properties Change Flags | Different aspects of the fill
// properties that can be changed individually.
//@flag OD_CHANGE_FILL_COLOR | Change the fill color.
#define OD_CHANGE_FILL_COLOR 0x0001
//@flag OD_CHANGE_FILL_TRANSPARENT | Change the fill transparacy.
#define OD_CHANGE_FILL_TRANSPARENT 0x0002
//@flag OD_CHANGE_FILL_STYLE | Change the fill style.
#define OD_CHANGE_FILL_STYLE 0x0004
//@flag OD_CHANGE_FILL_HATCH | Change the fill hatch setting.
#define OD_CHANGE_FILL_HATCH 0x0008
//@flag OD_CHANGE_FILL_BK_MODE | Change the fill background mode.
#define OD_CHANGE_FILL_BK_MODE 0x0010
//@flag OD_CHANGE_FILL_BK_COLOR | Change the fill background color.
#define OD_CHANGE_FILL_BK_COLOR 0x0020
//@flag OD_CHANGE_FILL_PATTERN | Change the fill pattern bitmap.
#define OD_CHANGE_FILL_PATTERN 0x0040

/////////////////////////////////////////////////////////////////////////////
// Fill property IDs

//@topic Fill Property Identifiers | Identify the properties contained by
// <c CODFillProperties> objects. The CODFillProperties class is a property
// container for these sub-properties. These property identifiers are
// unique within a fill properties container. These identifiers are used
// in conjunction with the <c IODPropertyContainer> interface implemented
// by the fill property container.
//@flag OD_FILL_COLOR | Identifier for the fill color property.
#define OD_FILL_COLOR                     1
//@flag OD_FILL_TRANSPARENT | Identifier for the transparent flag property.
#define OD_FILL_TRANSPARENT               2
//@flag OD_FILL_STYLE | Identifier for the fill style property.
#define OD_FILL_STYLE                     3
//@flag OD_FILL_HATCH | Identifier for the hatch property.
#define OD_FILL_HATCH                     4
//@flag OD_FILL_BKMODE | Identifier for the background mode property.
#define OD_FILL_BKMODE                    5
//@flag OD_FILL_BKCOLOR | Identifier for the background color property.
#define OD_FILL_BKCOLOR                   6

///////////////////////////////////////////////////////
// Fill defaults

//@const Default fill color: White
const COLORREF odg_crDeafultFillColor = RGB(255,255,255);
//@const Default transparent fill setting: FALSE
const BOOL odg_bDefaultFillTransparent = FALSE;
//@const Default fill style: Solid
const int odg_nDefaultFillStyle = BS_SOLID;
//@const Default fill hatch: Backward diagonal
const int odg_nDefaultFillHatch = HS_BDIAGONAL;
//@const Default background mode: Transparent
const int odg_nDefaultFillBkMode = TRANSPARENT;
//@const Default background color: White
const COLORREF odg_crDefaultFillBkColor = RGB(255,255,255);
// Default fill pattern: NULL
#define OD_DEFAULT_FILL_PATTERN NULL

/////////////////////////////////////////////////////////////////////////////
// CODFillProperties
//
//@class This set of properties determines how a component is filled. Normally,
// the component is either not filled or filled with a solid color. You can also
// specify hatching and patterns.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by fill property objects has a
// unique identifier (see <t Fill Property Identifiers>) for getting and
// setting each value. There are also methods to directly set each property.
//
//@base public | CODProperty
//@base public | CPropertyContainer<lt>IODPropertyContainer, sfl::CPropertyAccessor<lt>CODFillProperties<gt> <gt>
//
class CODFillProperties : public CODProperty, 
	public sfl::CPropertyContainer<IODPropertyContainer, sfl::CPropertyAccessor<CODFillProperties> >
{
	DECLARE_SERIAL(CODFillProperties)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODFillProperties(int nId = OD_PROP_FILL);
	//@cmember
	/* Copy constructor. */
	CODFillProperties(const CODFillProperties& propFill);
	//@cmember
	/* Destructor. */
	virtual ~CODFillProperties();

// Attributes
protected:
	//@cmember
	/* The fill color. */
	COLORREF m_crColor;
	//@cmember
	/* The transparent fill setting */
	BOOL m_bTransparent;
	//@cmember
	/* The fill style. */
	int m_nStyle;
	//@cmember
	/* The hatching style. */
	int m_nHatch;
	//@cmember
	/* The background mode for a hatched brush. */
	int m_nBkMode;
	//@cmember
	/* The background color for a hatched brush. */
	COLORREF m_crBkColor;
	//@cmember
	/* A pointer to the bitmap to be used for a fill pattern. */
	sfl::SECDib* m_pPattern;
	//@cmember
	/* A temporary pointer to the bitmap used for creating the brush. */
	CBitmap* m_pBitmap;
	//@cmember
	/* Cached GDI brush. */
	CBrush* m_pBrush;

public:
	//@cmember
	/* Gets the fill color. */
	COLORREF GetColor() const;
	//@cmember
	/* Sets the fill color. */
	void SetColor(const COLORREF crColor);

	//@cmember
	/* Gets the transparent setting. */
	BOOL GetTransparent() const;
	//@cmember
	/* Sets the transparency. */
	void SetTransparent(const BOOL bTransparent);

	//@cmember
	/* Gets the fill style. */
	int GetStyle() const;
	//@cmember
	/* Sets the fill style. */
	void SetStyle(const int nPenStyle);

	//@cmember
	/* Gets the background mode. */
	int GetBkMode() const;
	//@cmember
	/* Sets the background mode. */
	void SetBkMode(const int nBkMode);

	//@cmember
	/* Gets the background color. */
	COLORREF GetBkColor() const;
	//@cmember
	/* Sets the background color. */
	void SetBkColor(const COLORREF crBkColor);

	//@cmember
	/* Gets the hatch style. */
	int GetHatch() const;
	//@cmember
	/* Sets the hatch style. */
	void SetHatch(const int nHatch);

	//@cmember
	/* Gets the bitmap used for the fill pattern. */
	sfl::SECDib* GetPattern() const;
	//@cmember
	/* Sets the bitmap used for the fill pattern. */
	void SetPattern(sfl::SECDib* pPattern);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Sets this set of fill properties equal to another. */
	CODFillProperties& operator=(const CODFillProperties& propFill);

	//@cmember
	/* Determines if another set of fill properties is equal to this one. */
	BOOL operator==(const CODFillProperties propFill) const;

	//@cmember
	/* Creates a GDI brush object. The caller is responsible for freeing this memory! */
	CBrush* CreateBrush(CDC* pDC = NULL);

	//@cmember
	/* Returns a pointer to the cached GDI brush object. */
	CBrush* GetBrush(CDC* pDC = NULL);

	//@cmember
	/* Releases the cached brush object. */
	void ReleaseBrush();

	//@cmember
	/* Makes a copy of this properties object. */
	virtual CODProperty* Dup();
	//@cmember
	/* Merges another set of properties with this one. */
	virtual void Merge(CODProperty* pProperty, DWORD dwChangeFlags = OD_CHANGE_ALL);
	//@cmember
	/* Determines if another set of properties is equal to this one. */
	virtual BOOL IsEqual(CODProperty* pProp);

	// The GUID map implements the QueryGuid function
	BEGIN_GUID_MAP(CODFillProperties)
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
	/* Registers the fill property meta-data. */
	bool RegisterProperties();
	
// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif
};

/////////////////////////////////////////////////////////////////////////////
// CODFillProperties inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODFillProperties::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODFillProperties::Release()
{
	return CODProperty::Release();
}

//@mfunc Gets the fill color.
//@rdesc The fill color.
inline COLORREF CODFillProperties::GetColor() const
{
	return m_crColor;
}

//@mfunc Gets the transparent setting.
//@rdesc Non-zero if the fill is transparent.
inline BOOL CODFillProperties::GetTransparent() const
{
	return m_bTransparent;
}

//@mfunc Sets whether the fill is transparent or not.
//@rdesc void
//@parm Non-zero to perform no filling, FALSE to use the other settings to fill.
inline void CODFillProperties::SetTransparent(const BOOL bTransparent)
{
	m_bTransparent = bTransparent;
}

//@mfunc Gets the fill style.
//@rdesc One of the following values:
//@flag BS_NULL | No fill.
//@flag BS_SOLID | Solid fill.
//@flag BS_HATCHED | Hatched fill.
//@flag BS_PATTERN | Pattern fill.
inline int CODFillProperties::GetStyle() const
{
	return m_nStyle;
}

//@mfunc Gets the hatch style.
//@rdesc On of the following values:
//@flag HS_BDIAGONAL | A 45-degree upward, left-to-right hatch.
//@flag HS_CROSS | Horizontal and vertical crosshatch.
//@flag HS_DIAGCROSS | 45-degree crosshatch.
//@flag HS_FDIAGONAL | A 45-degree downward, left-to-right hatch.
//@flag HS_HORIZONTAL | Horizontal hatch.
//@flag HS_VERTICAL | Vertical hatch.
inline int CODFillProperties::GetHatch() const
{
	return m_nHatch;
}

//@mfunc Gets the background mode.
//@rdesc One of these values:
//@flag TRANSPARENT | Transparent background.
//@flag OPAQUE | Opaque background.
inline int CODFillProperties::GetBkMode() const
{
	return m_nBkMode;
}

//@mfunc Gets the background color.
//@rdesc The color used in-between the hatches.
inline COLORREF CODFillProperties::GetBkColor() const
{
	return m_crBkColor;
}

//@mfunc Sets the background color.
//@rdesc void
//@parm The new color to appear between hatches. The background
// mode must be set to OPAQUE for this to show up.
inline void CODFillProperties::SetBkColor(const COLORREF crBkColor)
{
	m_crBkColor = crBkColor;
}

//@mfunc Gets the device independent bitmap used as a fill pattern.
//@rdesc A pointer to the bitmap.
inline sfl::SECDib* CODFillProperties::GetPattern() const
{
	return m_pPattern;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODFillProperties::Dup()
{
	return new CODFillProperties(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODFillProperties member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODFILLPROP_H__

/////////////////////////////////////////////////////////////////////////////
