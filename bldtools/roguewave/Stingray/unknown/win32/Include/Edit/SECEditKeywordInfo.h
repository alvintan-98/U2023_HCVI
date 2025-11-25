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

#ifndef __SECEDITKEYWORDINFO_H__
#define __SECEDITKEYWORDINFO_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditKeywordInfo.h: interface for the SECEditKeywordMgr class.
//
//////////////////////////////////////////////////////////////////////

// This class will manage keyword types
// for the different consumers of keywords

/////////////////////////////
// AutoDuck tag block block for SECEditKeywordInfo
//@doc SECEditKeywordInfo
//@mfunc  | SECEditKeywordInfo | SECEditKeywordInfo | Constructs a SECEditKeywordInfo object.
//@xref <c SECEditKeywordInfo>

//@doc SECEditKeywordInfo
//@mdata CString  | SECEditKeywordInfo | m_strStartChars | 
// The characters that may start a keyword (e.g., a multiline line comment).  If empty, the character in the map 
// will be used.
//@xref <c SECEditKeywordInfo> <md SECEditKeywordInfo::m_strEndChars> <md SECEditKeywordInfo::m_strSpacerChars>

//@doc SECEditKeywordInfo
//@mdata CString  | SECEditKeywordInfo | m_strEndChars |
// These are the characters that may end a keyword (e.g., a multiline comment).  If empty, the keyword will 
// go to the end of the line.
//@xref <c SECEditKeywordInfo> <md SECEditKeywordInfo::m_strStartChars> <md SECEditKeywordInfo::m_strSpacerChars>

//@doc SECEditKeywordInfo
//@mdata unsigned short  | SECEditKeywordInfo | m_nColorInfo | 
// This color is used to render this keyword.
//@xref <c SECEditKeywordInfo>

//@doc SECEditKeywordInfo
//@mdata BOOL | SECEditKeywordInfo | m_bMultiLine | Flag indicating if this
// keyword spans multiple lines.
//@xref <c SECEditKeywordInfo>


//@doc SECEditKeywordInfo
//@mdata CString | SECEditKeywordInfo | m_strEscapeChar |
// An escape sequence for the ending of this keyword, such as backslash in C++
//@xref <c SECEditKeywordInfo>

// adinsert AutoDuck insertion point for SECEditKeywordInfo
//@doc SECEditKeywordInfo
//@class This class represents special keyword types (e.g., quotes, comments, etc.).
class SECEditKeywordInfo
{
public:
//@access Construction
	
	//@cmember
	/* Constructs an SECEditKeywordInfo object. */
	SECEditKeywordInfo(){};
	virtual ~SECEditKeywordInfo(){};
	
	
	//@cmember
	/* The characters that may start the keyword. */
	CString m_strStartChars;

	//@cmember
	/* The characters that may end the keyword. */
	CString m_strEndChars;

	//@cmember
	/* An escape sequence for the ending of this keyword, such as backslash in C++ */
	CString m_strEscapeChar;
	
	//@cmember
	/* The color used to render this keyword. */
	unsigned short m_nColorInfo;

	//@cmember
	/* Flag indicating if this keyword spans multiple lines. */
	BOOL m_bMultiLine;
};



/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITKEYWORDINFO_H__
