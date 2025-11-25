/*************************************************************
** This is a part of the Objective Edit C++ class library.  **
** Copyright (C) 1999, 2002 Rogue Wave Software Inc.        **
** All rights reserved.                                     **
**                                                          **
** This source code is only intended as a supplement to the **
** Objective Edit Class Reference and related               **
** electronic documentation provided with the library.      **
** See these sources for detailed information regarding the **
** Objective Edit class library.                            **
*************************************************************/

#ifndef __SECEDITCOLORINFO_H__
#define __SECEDITCOLORINFO_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditColorInfo.h: interface for the SECEditColorInfo class.
//
//////////////////////////////////////////////////////////////////////

// This class holds an array of SECEditColorInfo structures
// These structures hold information about the forecolor, backcolor, and
// the font to use for rendering

// Keyword info is stored as indexes into this array

// Possibly we may support some named keyword types.

// However, here is the mapping:

// 0 = default text
// 1 = keywords
// 2 = operators
// 3 = comments
// 4 = strings
// 5 = numbers
// etc... these are just for reference

//@struct SECEditColorInfo | Holds information about the foreground color, 
// background color, and font to use for rendering characters.
struct SECEditColorInfo
{
	// Configurable Data
	COLORREF m_clrText;
	COLORREF m_clrBack;
	BOOL m_bForeColorAutomatic;
	BOOL m_bBackColorAutomatic;

	// Fixed data, not written out
	unsigned short m_nFont;
	CString m_strDisplayName;
	BOOL m_bConfigurable;
	SECEditColorInfo()
	{
		m_nFont = 0;
		m_clrText = RGB(0, 0, 0);
		m_clrBack = RGB(255, 255, 255);
		m_bForeColorAutomatic = FALSE;
		m_bBackColorAutomatic = FALSE;
		m_bConfigurable = TRUE;
	}
};

class SECEditFontInfo
{
public:
	int GetTabCharWidth() const;
	int GetLineHeight() const;
	int GetCharWidth() const;
	SECEditFontInfo();
	virtual ~SECEditFontInfo();

	// Information Context that is used when calculating
	// offsets into the text. Must have the correct font
	// selected into it.
	CDC m_IC;

	// Info about the selected font. Currently Unused
	TEXTMETRIC m_tm;


	// This is the font list
	// Always has only font 0, others may be used
	// in derived classes or int he future
	// Example: could use a bold font for keywords
	// and an italic font for comments.
	// This only works with Fixed Pitch True Type fonts
	CTypedPtrArray<CPtrArray, CFont*> m_fontarray;

	// These are valid for the screen only
	// Average Char Width for this font, could be replaced with m_TM
	int m_nCharWidth;

	// Line Height for this font, could be replaced with m_TM
	int m_nLineHeight;

	// The width of the character that is used to draw a tab
	// when ShowWhitespace is enabled
	int m_nTabCharWidth;

	// The width of a space
	int m_nSpaceCharWidth;

	CString m_strFaceName;
	int m_nPointSize;
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITCOLORINFO_H__
