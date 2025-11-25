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

#ifndef __ISECEDITLANGCONFIG_H__
#define __ISECEDITLANGCONFIG_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// ISECEditLangConfig.h: interface for the ISECEditLangConfig class.
//
//////////////////////////////////////////////////////////////////////

typedef CMap<CString,LPCTSTR,SECEditKeywordInfo*,SECEditKeywordInfo*> SECEditKeywordInfoMap;
typedef CMap<CString,LPCTSTR,unsigned short,unsigned short> SECEditColorGroupMap;
typedef CArray<SECEditColorInfo*,SECEditColorInfo*> SECEditColorInfoArray;
typedef SECBitArray<65535, DWORD> SECEditCharacterFlags;
typedef CTypedPtrList<CPtrList, SECEditKeywordInfo*>  SECEditKeywordInfoList;


/////////////////////////////
// AutoDuck tag block block for ISECEditLangConfig 

//@doc ISECEditLangConfig
//@mfunc SECEditKeywordInfo*  | ISECEditLangConfig | GetSpecialKeyword | 
// Examines a string for token-based keywords. 
//@parm LPCTSTR  | lpszStartChars | Points to a string buffer that will contain
// the token-based keyword, if found.
//@parmopt  SECEditKeywordType | keytype | secKT_All | The type of keyword to 
// look for.  See <t SECEditKeywordType>
//@parmopt  int | nLookAhead | 1 | The number of characters to look ahead.
//@xref <c ISECEditLangConfig> <c SECEditKeywordInfo> <t SECEditKeywordType> <mf ISECEditLangConfig::GetSpecialKeywords>

//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | GetSpecialKeywords | 
// Retrieves a list of token-based keywords. 
//@parm SECEditKeywordInfoList&  | keylist | Output parameter.  Contains
// SECEditKeywordInfo objects for each keyword.
//@parm  SECEditKeywordType keytype =  | secKT_All | The type of keyword to 
// look for.  See <t SECEditKeywordType>.
//@xref <c ISECEditLangConfig> <c SECEditKeywordInfo> <t SECEditKeywordType> <mf ISECEditLangConfig::GetSpecialKeyword>


//@doc ISECEditLangConfig
//@mfunc CString  | ISECEditLangConfig | GetLangId | 
// Retrieves the identifier for this language configuration.
//@comm Language configurations are identifed by strings.  For example,
// "C++", "J++", etc.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetLangId>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetLangId | 
// Sets the identifier of this language configuraion. 
//@parm LPCTSTR  | lpszLangId | Points to the new name for this 
// language configuration.
//@comm Language configurations are identifed by strings.  For example,
// "C++", "J++", etc.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetLangId>


//@doc ISECEditLangConfig
//@mfunc unsigned  short | ISECEditLangConfig |GetDefaultIndex | 
// Retrieves the default index for the given color group.
// There are four predefined color groups which include color information
// for default text, selected text, numbers, and operators.  Use this 
// method to obtain the index into the color group for the desired default setting.
//@parm unsigned short  | nDefGroupID | The specified color group.  Valid
// values include:<nl>
// <tab>SECEDIT_DEFAULT_TEXT<nl>
// <tab>SECEDIT_TEXT_SELECTION<nl>
// <tab>SECEDIT_NUMBER<nl>
// <tab>SECEDIT_OPERATOR
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetDefaultColorInfo>


//@doc ISECEditLangConfig
//@mfunc SECEditColorInfo*  | ISECEditLangConfig | GetDefaultColorInfo | 
// Retrieves the color info for the given color group.
// There are four predefined color groups which include color information
// for default text, selected text, numbers, and operators.  Use this 
// method to obtain color information for the desired default setting.
//@parm unsigned short  | nDefGroupID | The specified color group. Valid
// values include:<nl>
// <tab>SECEDIT_DEFAULT_TEXT<nl>
// <tab>SECEDIT_TEXT_SELECTION<nl>
// <tab>SECEDIT_NUMBER<nl>
// <tab>SECEDIT_OPERATOR
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetDefaultIndex>


//@doc ISECEditLangConfig
//@mfunc int  | ISECEditLangConfig | GetColorInfoCount | 
// Retrieves the number of color groups defined.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetDefaultColorInfo>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | IsKeyword | 
// Compares a string against the list of keywords.
//@parm LPCTSTR | lpszKeyword | Points to the keyword to look up.
//@parm  int | nLength | The length of lpszKeyword.
//@parm  unsigned short&  | nOffset | Offset into an internal array of
// color info objects that describes the colors to render the found
// keyword.
//@rdesc Returns non-zero if a keyword was located; otherwise returns 0.
//@xref <c ISECEditLangConfig>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetShowWhitespace | 
// Enables the display of white space using visible characters.
//@parm BOOL  | v | If non-zero, enables the display of white space
// as visible characters; otherwise, white characters are displayed
// only as spaces between text.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetShowWhitespace>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetShowWhitespace | 
// Queries whether whitespace is represented by visible characters.
//@rdesc Returns non-zero if white space is being displayed as 
// visible characters; otherwise, returns 0.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetShowWhitespace>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetReplaceTabs | 
// Enables replacing tab keys with spaces. 
//@parm BOOL  | v | If non-zero, tabs are converted to spaces as they
// are input.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetReplaceTabs>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetReplaceTabs | 
// Queries the enablement of tab replacment with spaces.
//@rdesc Return non-zero if tabs are replaced with spaces as they
// are input by the user; otherwise, returns 0.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetReplaceTabs>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetVirtualWhitespace | 
// Enables virtual whitespace in the editor.  Enabling virtual whitespace
// allows the user to position the cursor beyond the bounds of the 
// currently entered text.
//@parm BOOL  | v | If non-zero, enables virtual whitespace.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetVirtualWhitespace>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetVirtualWhitespace | 
// Queries the enablement of virtual whitespace.
//@rdesc Returns non-zero if virtual whitespace is enabled;
// otherwise 0.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetVirtualWhitespace>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetOperators | 
// Sets the characters that are interpreted as operators.
//@parm LPCTSTR  | lpszOperators | Points to a string containing
// operator characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetOperators>


//@doc ISECEditLangConfig
//@mfunc CString  | ISECEditLangConfig | GetOperators | 
// Retrieves the characters interpreted as operators.
//@rdesc Returns a string containing the operator characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetOperators>

//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetEscapeCharacters | 
// Sets the characters interpreted as escape characters.
//@parm LPCTSTR  | lpszEscapeChars | Points to a string containing 
// the new escape characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetEscapeCharacters>


//@doc ISECEditLangConfig
//@mfunc CString  | ISECEditLangConfig | GetEscapeCharacters | 
// Retrieves the characters interpreted as escape characters.
//@rdesc Returns a string containing the current escape characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetEscapeCharacters>

//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetWhitespace | 
// Sets the characters that are interpreted as white space.
//@parm LPCTSTR  | lpszWhitespace | Points to a string containing
// white space characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetWhitespace>


//@doc ISECEditLangConfig
//@mfunc CString  | ISECEditLangConfig | GetWhitespace | 
// Retrieves the characters interpreted as white space.
//@rdesc Returns a string containing the current white space characters.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetWhitespace>


//@doc ISECEditLangConfig
//@mfunc int  | ISECEditLangConfig | GetTabSize | 
// Retrieves the number of spaces equivalent to a tab.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetTabSize>


//@doc ISECEditLangConfig
//@mfunc int  | ISECEditLangConfig | SetTabSize | 
// Sets the number of spaces equivalent to a tab.
//@parm const int  | nTabSize | Tab key advance.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetTabSize>

//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetAutoIndent | 
// Queries the enablement of auto-indent.
//@rdesc Returns non-zero if auto-indent is enabled; otherwise 0.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetAutoIndent>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetAutoIndent | 
// Enables auto-indent.  Auto-indent places the cursor on the same
// column as the first non-white character of the current line when
// a new line is created by pressing the \<Enter\> key.
//@parm const BOOL  | bAutoIndent | If non-zero, enables auto-indent.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetAutoIndent>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetMatchCase | 
// Queries the enablement of keyword case matching.
//@rdesc Returns non-zero if keywords are matched in a 
// case sensitive manner; otherwise 0.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetMatchCase>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetMatchCase | 
// Enables keyword case matching.
//@parm BOOL  | bMatchCase | If non-zero, enables case
// matching for keywords.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetMatchCase>


//@doc ISECEditLangConfig
//@mfunc CString  | ISECEditLangConfig | GetFontFaceName | 
// Retrieves the name of the current font.
// @rdesc Returns a string with the current font face name.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetFontFaceName>


//@doc ISECEditLangConfig
//@mfunc  void  | ISECEditLangConfig | SetFontFaceName | 
// Sets the current font.
//@parm LPCTSTR  | lpszFaceName | Points to a string containing
// the font name to set.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetFontFaceName>


//@doc ISECEditLangConfig
//@mfunc int  | ISECEditLangConfig | GetFontSize | 
// Retrieves the current font size.
//@rdesc Returns the point size for the current font.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetFontSize>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetFontSize | 
// Sets the current font size.
//@parm int  | nFontSize | The new font point size.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetFontSize>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetFontItalic | 
//  Queries the enablement of italic font.
//@rdesc Returns non-zero if the current font is italic.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetFontItalic>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetFontItalic | 
// Enables italic font.
//@parm BOOL  | bFontItalic | If non-zero, sets the font
// to be italic.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetFontItalic>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | GetFontBold | 
// Queries the enablement of bold font.
//@rdesc Returns non-zero if the current font is bold.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::SetFontBold>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetFontBold | 
// Enables bold font.
//@parm BOOL  | bFontBold | If non-zero, enables bold font.
//@xref <c ISECEditLangConfig> <mf ISECEditLangConfig::GetFontBold>


//@doc ISECEditLangConfig
//@mfunc BOOL  | ISECEditLangConfig | IsKWCharacter | 
// Queries whether a character is a token keyword character.
//@parm unsigned int  | nChar | 
//@parm  SECEditKWChars  | kwchars | The type of keyword characters.
// See <t SECEditKWChars>
//@xref <c ISECEditLangConfig> <t SECEditKWChars> <mf ISECEditLangConfig::SetKWCharacters>


//@doc ISECEditLangConfig
//@mfunc void  | ISECEditLangConfig | SetKWCharacters | 
// Sets token based keyword characters. 
//@parm LPCTSTR  | lpszChars | Points to a string containing the
// keyword characters.
//@parm  SECEditKWChars  | kwchars | The type of keyword characters.
// See <t SECEditKWChars>
//@parmopt  BOOL | bReplaceAll | FALSE | If true, replaces the existing
// keyword characters; otherwise, adds to the existing keyword characters.
//@xref <c ISECEditLangConfig> <t SECEditKWChars> <mf ISECEditLangConfig::IsKWCharacter>


//@doc ISECEditLangConfig
//@mfunc SECEditColorInfo*  | ISECEditLangConfig | GetColorInfo | 
// Retrieves color group information for a given color group.
//@parm int  | nIndex | Index for the given color group.
//@rdesc Returns a pointer to a SECEditColorInfo object corresponding
// to the given color group.
//@xref <c ISECEditLangConfig>


// adinsert AutoDuck insertion point for ISECEditLangConfig 

//@doc ISECEditLangConfig
//@class ISECEditLangConfig provides an interface that other objects use to access 
// the language configuration class, SECEditLangConfig.  This interface provides methods
// for retrieving and assigning the various settings which make up a language 
// definition.
//
// A language configuration constitutes the information to provide the proper 
// syntax coloring for a given programming language (e.g., C++, J++, VBScript, etc.).
// This includes a list of keywords, operators, delimiters, and what colors and fonts
// they should be rendered with.
//
// This interface derives from ISubject.  SECEditLangConfig objects which derive
// from this interface are observed by the SECEdit model object (using the subject-observer 
// design pattern) .  The model is in turn observed by the viewport, which must reflect
// changes in the model (including language configuration changes) to the user.
//@xref <c SECEditLangConfig> <c SECEdit> <c SECEditViewport>
//@base public | ISubject
class ISECEditLangConfig : public sfl::ISubject
{
public:

	//@cmember
	/* Queries the enablement of auto-indent. */
	virtual BOOL GetAutoIndent() const  = 0;
	
	//@cmember
	/* Retrieves color group information. */
	virtual	SECEditColorInfo* GetColorInfo(int nIndex)  = 0;

	//@cmember
	/* Retrieves the number of color groups defined. */
	virtual int GetColorInfoCount()  = 0;

	//@cmember
	/* Retrieves the color info used to render normal text. */
	virtual SECEditColorInfo* GetDefaultColorInfo(unsigned short nDefGroupID)  = 0;
	
	//@cmember
	/* Retrieves the index for the default color used to render normal text. */
	virtual unsigned short GetDefaultIndex(unsigned short nDefGroupID)  = 0;
	
	virtual SECEditColorInfoArray* GetEditFontArrayPtr()  = 0;

	//@cmember
	/* Queries the enablement of bold font. */
	virtual BOOL GetFontBold()  = 0;
	
	//@cmember
	/* Retrieves the current font. */
	virtual CString GetFontFaceName()  = 0;
	
	//@cmember
	/* Queries the enablement of italic font. */
	virtual BOOL GetFontItalic()  = 0;
	
	//@cmember
	/* Retrieves the current font size. */
	virtual int GetFontSize()  = 0;
	
	//@cmember
	/* Retrieves the identifier for this language configuration.  */
	virtual CString GetLangId()  = 0;

	//@cmember
	/* Queries the enablement of keyword case matching. */
	virtual BOOL GetMatchCase()  = 0;
	
	//@cmember
	/* Queries the enablement of tab replacment with spaces. */
	virtual BOOL GetReplaceTabs()  = 0;

	//@cmember
	/* Queries whether whitespace is represented by visible characters. */
	virtual BOOL GetShowWhitespace()  = 0;

	//@cmember
	/* Examines a string for keywords. */
	virtual SECEditKeywordInfo* GetSpecialKeyword(LPCTSTR lpszStartChars, int nLength, int nTokenLength, SECEditKeywordType keytype = secKT_All) = 0;

	/*retrieve the list of simple keywords, for use in regexp matching and HTML output */

	virtual void GetSimpleKeywords(CList<CString,CString&>& wordlist) = 0;

	//@cmember
	/* Retrieves a list of keywords. */
	virtual void GetSpecialKeywords(SECEditKeywordInfoList& keylist, SECEditKeywordType keytype = secKT_All)  = 0;

	//@cmember
	/* Retrieves the number of columns the tab key advances the cursor. */
	virtual int GetTabSize() const  = 0;
	
	//@cmember
	/* Queries the enablement of virtual whitespace. */
	virtual BOOL GetVirtualWhitespace()  = 0;

	//@cmember
	/* Compares a string against the list of keywords. */
	virtual int IsKeyword(LPCTSTR lpszKeyword, int nLength, unsigned short& nOffset)  = 0;

	//@cmember
	/* Queries whether a character is a token keyword character. */
	virtual BOOL IsKWCharacter(unsigned int nChar, SECEditKWChars kwchars)  = 0;
	
	//@cmember
	/* Enables auto-indent. */
	virtual void SetAutoIndent(const BOOL bAutoIndent)  = 0;

	//@cmember
	/* Enables bold font. */
	virtual void SetFontBold(BOOL bFontBold)  = 0;

	//@cmember
	/* Sets the current font. */
	virtual  void SetFontFaceName(LPCTSTR lpszFaceName)  = 0;

	//@cmember
	/* Enables italic font. */
	virtual void SetFontItalic(BOOL bFontItalic)   = 0;

	//@cmember
	/* Sets the current font size. */
	virtual void SetFontSize(int nFontSize)  = 0;

	//@cmember
	/* Sets token based keyword characters. */
	virtual void SetKWCharacters(LPCTSTR lpszChars, SECEditKWChars kwchars, BOOL bReplaceAll = FALSE)  = 0;

	//@cmember
	/* Sets the identifier of this language configuraion. */
	virtual void SetLangId(LPCTSTR lpszLangId)  = 0;

	//@cmember
	/* Enables keyword case matching. */
	virtual void SetMatchCase(BOOL bMatchCase)  = 0;

	//@cmember
	/* Enables replacing tab keys with spaces. */
	virtual void SetReplaceTabs(BOOL v)  = 0;
	
	//@cmember
	/* Enables the display of white space using visible characters. */
	virtual void SetShowWhitespace(BOOL v)  = 0;

	//@cmember
	/* Sets the number of columns the tab key advances the cursor. */
	virtual int SetTabSize(const int nTabSize)  = 0;

	//@cmember
	/* Enables virtual whitespace in the editor. */
	virtual void SetVirtualWhitespace(BOOL v)  = 0;
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__ISECEDITLANGCONFIG_H__
