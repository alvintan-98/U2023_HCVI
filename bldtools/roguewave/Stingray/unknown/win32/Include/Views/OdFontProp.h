/////////////////////////////////////////////////////////////////////////////
//@doc CODFontProperties
//@module OdFontProp.h | Interface of the <c CODFontProperties> class.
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

#ifndef __ODFONTPROP_H__
#define __ODFONTPROP_H__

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
// Fill change flags

//@topic Font Properties Change Flags | Different aspects of the font 
// properties that can be changed individually.
//@flag OD_CHANGE_FONT_FACE_NAME | Change the font face name.
#define OD_CHANGE_FONT_FACE_NAME 0x0001
//@flag OD_CHANGE_FONT_POINT_SIZE | Change the font height.
#define OD_CHANGE_FONT_POINT_SIZE 0x0002
//@flag OD_CHANGE_FONT_COLOR | Change the font color.
#define OD_CHANGE_FONT_COLOR 0x0004
//@flag OD_CHANGE_FONT_WEIGHT | Change the font weight.
#define OD_CHANGE_FONT_WEIGHT 0x0008
//@flag OD_CHANGE_FONT_ITALIC | Change the italic setting of the font.
#define OD_CHANGE_FONT_ITALIC 0x0010
//@flag OD_CHANGE_FONT_UNDERLINE | Change the underline setting of the font.
#define OD_CHANGE_FONT_UNDERLINE 0x0020
//@flag OD_CHANGE_FONT_STRIKEOUT | Change the strike out setting of the font.
#define OD_CHANGE_FONT_STRIKEOUT 0x0040
//@flag OD_CHANGE_FONT_HEIGHT | Change the font height.
#define OD_CHANGE_FONT_HEIGHT OD_CHANGE_FONT_POINT_SIZE

/////////////////////////////////////////////////////////////////////////////
// Font property IDs

//@topic Font Property Identifiers | Identify the properties contained by
// <c CODFontProperties> objects. The CODFontProperties class is a property
// container for the these sub-properties. These property identifiers are
// unique within a font properties container. These identifiers are used
// in conjunction with the <c IODPropertyContainer> interface implemented
// by the font property container.
//@flag OD_FONT_FACE_NAME | Identifier for the font face name.
#define OD_FONT_FACE_NAME                1
//@flag OD_FONT_POINT_SIZE | Identifier for the font point size.
#define OD_FONT_POINT_SIZE               2
//@flag OD_FONT_COLOR | Identifier for the font color.
#define OD_FONT_COLOR                    3
//@flag OD_FONT_WEIGHT | Identifier for the font weight.
#define OD_FONT_WEIGHT                   4
//@flag OD_FONT_ITALIC | Identifier for the italic property.
#define OD_FONT_ITALIC                   5
//@flag OD_FONT_UNDERLINE | Identifier for the underline property.
#define OD_FONT_UNDERLINE                6
//@flag OD_FONT_STRIKEOUT | Identifier for the strikeout property.
#define OD_FONT_STRIKEOUT                7
//@flag OD_FONT_HEIGHT | Identifier for the font height property.
#define OD_FONT_HEIGHT                   8

/////////////////////////////////////////////////////////////////////////////
// Font defaults

//@const Default font face name: Times New Roman
const TCHAR odg_lpszDefaultFontFaceName[] = _T("Times New Roman");
//@const Default font color: Black
const COLORREF odg_crDefaultFontColor = RGB(0,0,0);
//@const Default font point size: 10
const int odg_nDefaultFontPointSize = 10;
//@const Default font weight: FW_NORMAL
const int odg_nDefaultFontWeight = FW_NORMAL;
//@const Default font italic: FALSE
const BOOL odg_bDefaultFontItalic = FALSE;
//@const Default font underline: FALSE
const BOOL odg_bDefaultFontUnderline = FALSE;
//@const Default font strikeout: FALSE
const BOOL odg_bDefaultFontStrikeout = FALSE;

/////////////////////////////////////////////////////////////////////////////
// CODFontProperties

//@class Font properties determine how the text appears for a component (if
// it has any text). It contains members that describe the aspects of a
// given font and has a <mf CODFontProperties::CreateFont> method for actually
// creating a font that can be selected into a device context.
//
// This class is both a property and a container for properties. It implements
// the <c IODPropertyContainer> interface for getting and setting values that
// it contains. Each sub-property contained by font property objects has a
// unique identifier (see <t Font Property Identifiers>) for getting and
// setting each value. There are also methods to directly set each property.
//
// Note that Objective Views can only use True Type fonts.
//
//@base public | CODProperty
//@base public | public CPropertyContainer<lt>IODPropertyContainer, CODPropertyAccessor<lt>CODFontProperties<gt> <gt>
//
class CODFontProperties : public CODProperty, 
	public sfl::CPropertyContainer<IODPropertyContainer, CODPropertyAccessor<CODFontProperties> >
{
	DECLARE_SERIAL(CODFontProperties)

// Construction/Destruction
public:
	//@cmember
	/* Constructor. */
	CODFontProperties(int nId = OD_PROP_FONT);
	//@cmember
	/* Copy constructor. */
	CODFontProperties(const CODFontProperties& propFont);
	//@cmember
	/* Destructor. */
	virtual ~CODFontProperties();

// Attributes
protected:
	//@cmember
	/* The name of the font. */
	CString m_strFaceName;
	//@cmember
	/* The point size of the font. */
	int m_nPointSize;
	//@cmember
	/* Height of the font in logical units. */
	int m_nHeight;
	//@cmember
	/* The font color. */
	COLORREF m_crColor;
	//@cmember
	/* The weight of the font (normal, bold, etc.) */
	int m_nWeight;
	//@cmember
	/* The italic setting of the font. */
	BOOL m_bItalic;
	//@cmember
	/* The underline setting of the font. */
	BOOL m_bUnderline;
	//@cmember
	/* The strike out setting of the font. */
	BOOL m_bStrikeout;
	//@cmember
	/* Cached GDI font. */
	CFont* m_pFont;

public:
	//@cmember
	/* Gets the face name of the font. */
	CString GetFaceName() const;
	//@cmember
	/* Sets the face name of the font. */
	void SetFaceName(LPCTSTR lpszFaceName);

	//@cmember
	/* Gets the point size of the font. */
	int GetPointSize() const;
	//@cmember
	/* Sets the point size of the font. */
	void SetPointSize(const int nPointSize, CDC* pDC = NULL);

	//@cmember
	/* Gets the height of the font in logical units. */
	int GetHeight() const;
	//@cmember
	/* Sets the height of the font in logical units. */
	void SetHeight(const int nHeight, CDC* pDC = NULL);

	//@cmember
	/* Gets the color of the font. */
	COLORREF GetColor() const;
	//@cmember
	/* Sets the color of the font. */
	void SetColor(const COLORREF crColor);

	//@cmember
	/* Gets the weight of the font. */
	int GetWeight() const;
	//@cmember
	/* Sets the weight of the font. */
	void SetWeight(const int nWeight);

	//@cmember
	/* Gets the italic setting of the font. */
	BOOL GetItalic() const;
	//@cmember
	/* Sets the italic setting of the font. */
	void SetItalic(const BOOL bItalic);

	//@cmember
	/* Gets the underline setting for the font. */
	BOOL GetUnderline() const;
	//@cmember
	/* Sets the underline setting for the font. */
	void SetUnderline(const BOOL bUnderline);

	//@cmember
	/* Gets the strike out setting for the font. */
	BOOL GetStrikeout() const;
	//@cmember
	/* Sets the strike out setting for the font. */
	void SetStrikeout(const BOOL bStrikeout);

// Operations
public:
	//@cmember
	/* Compare the property identifier with another identifier. */
	virtual BOOL CompareId(const int nId) const;

	//@cmember
	/* Sets this set of properties equal to another. */
	CODFontProperties& operator=(const CODFontProperties& propFont);

	//@cmember
	/* Determines if another set of properties is equal to this one. */
	BOOL operator==(const CODFontProperties propFont) const;

	//@cmember
	/* Creates a GDI font object. The caller is responsible for freeing this memory!*/
	CFont* CreateFont(CDC* pDC = NULL) const;

	//@cmember
	/* Returns a pointer to the cached GDI font object. */
	CFont* GetFont(CDC* pDC = NULL);

	//@cmember
	/* Releases the cached font object. */
	void ReleaseFont();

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

	BEGIN_GUID_MAP(CODFontProperties)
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
	/* Registers the font property meta-data. */
	bool RegisterProperties();
	
	/* Additional mutators for use with CODPropertyAccessor */
	void SetFaceNameEx(const CString faceName);
	void SetHeightEx(const int nHeight);
	void SetPointSizeEx(const int nPointSize);

// Implementation
public:
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

};

/////////////////////////////////////////////////////////////////////////////
// CODFontProperties inline methods

//@mfunc Add a reference to this object.
//@rdesc New reference count value.
inline ULONG CODFontProperties::AddRef()
{
	return CODProperty::AddRef();
}

//@mfunc Release a reference to this object.
//@rdesc New reference count value.
inline ULONG CODFontProperties::Release()
{
	return CODProperty::Release();
}

//@mfunc Gets the name of the font.
//@rdesc The face name.
inline CString CODFontProperties::GetFaceName() const
{
	return m_strFaceName;
}

//@mfunc Gets the point size of the font.
//@rdesc The point size.
inline int CODFontProperties::GetPointSize() const
{
	return m_nPointSize;
}

//@mfunc Gets the height of the font in logical units.
//@rdesc The font height.
inline int CODFontProperties::GetHeight() const
{
	return m_nHeight;
}

//@mfunc Gets the color of the font.
//@rdesc The color.
inline COLORREF CODFontProperties::GetColor() const
{
	return m_crColor;
}

//@mfunc Gets the weight of the font.
//@rdesc The weight value. Typical values are FW_NORMAL and FW_BOLD.
inline int CODFontProperties::GetWeight() const
{
	return m_nWeight;
}

//@mfunc Gets the italic setting of the font.
//@rdesc Non-zero if the font is italic.
inline BOOL CODFontProperties::GetItalic() const
{
	return m_bItalic;
}

//@mfunc Sets the italic setting of the font.
//@rdesc void
//@parm Non-zero to set the font to italic.
inline void CODFontProperties::SetItalic(const BOOL bItalic)
{
	m_bItalic = bItalic;
}

//@mfunc Gets the underline setting for the font.
//@rdesc Non-zero if the font is underlined.
inline BOOL CODFontProperties::GetUnderline() const
{
	return m_bUnderline;
}

//@mfunc Sets the underline setting for the font.
//@rdesc void
//@parm Non-zero to underline the font.
inline void CODFontProperties::SetUnderline(const BOOL bUnderline)
{
	m_bUnderline = bUnderline;
}

//@mfunc Gets the strike out setting for the font.
//@rdesc Non-zero if the font is stuck out.
inline BOOL CODFontProperties::GetStrikeout() const
{
	return m_bStrikeout;
}

//@mfunc Sets the strike out setting for the font.
//@rdesc void
//@parm Non-zero to strike out the font.
inline void CODFontProperties::SetStrikeout(const BOOL bStrikeout)
{
	m_bStrikeout = bStrikeout;
}

//@mfunc Creates a copy of this property.
//@rdesc A pointer to the new copy of the property. The caller is responsible
// for cleaning up this object.
inline CODProperty* CODFontProperties::Dup()
{
	return new CODFontProperties(*this);
}

/////////////////////////////////////////////////////////////////////////////
// CODFontProperties member variable descriptions

/////////////////////////////////////////////////////////////////////////////

// OV Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // __ODFONTPROP_H__

/////////////////////////////////////////////////////////////////////////////
