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

#ifndef __SECEDITLANGCONFIG_H__
#define __SECEDITLANGCONFIG_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// SECEditLangConfig.h : header file
//
#include "ISECEditLangConfig.h"



using stingray::foundation::IObserver;

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfig 


/////////////////////////////
// AutoDuck tag block block for SECEditLangConfig 


//@doc SECEditLangConfig
//@mfunc CString  | SECEditLangConfig | GetLangId | 
// Retrieves the identifier for this language configuration.
//@comm Language configurations are identifed by strings.  For example,
// "C++", "J++", etc.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetLangId>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetLangId | 
// Sets the identifier of this language configuraion. 
//@parm LPCTSTR  | lpszLangId | Points to the new name for this 
// language configuration.
//@comm Language configurations are identifed by strings.  For example,
// "C++", "J++", etc.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetLangId>



//@doc SECEditLangConfig
//@mfunc int  | SECEditLangConfig | GetColorInfoCount | 
// Retrieves the number of color groups defined.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetDefaultColorInfo>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetShowWhitespace | 
// Enables the display of white space using visible characters.
//@parm BOOL  | v | If non-zero, enables the display of white space
// as visible characters; otherwise, white characters are displayed
// only as spaces between text.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetShowWhitespace>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetShowWhitespace | 
// Queries whether whitespace is represented by visible characters.
//@rdesc Returns non-zero if white space is being displayed as 
// visible characters; otherwise, returns 0.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetShowWhitespace>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetReplaceTabs | 
// Enables replacing tab keys with spaces. 
//@parm BOOL  | v | If non-zero, tabs are converted to spaces as they
// are input.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetReplaceTabs>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetReplaceTabs | 
// Queries the enablement of tab replacment with spaces.
//@rdesc Return non-zero if tabs are replaced with spaces as they
// are input by the user; otherwise, returns 0.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetReplaceTabs>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetVirtualWhitespace | 
// Enables virtual whitespace in the editor.  Enabling virtual whitespace
// allows the user to position the cursor beyond the bounds of the 
// currently entered text.
//@parm BOOL  | v | If non-zero, enables virtual whitespace.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetVirtualWhitespace>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetVirtualWhitespace | 
// Queries the enablement of virtual whitespace.
//@rdesc Returns non-zero if virtual whitespace is enabled;
// otherwise 0.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetVirtualWhitespace>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetOperators | 
// Sets the characters that are interpreted as operators.
//@parm LPCTSTR  | lpszOperators | Points to a string containing
// operator characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetOperators>


//@doc SECEditLangConfig
//@mfunc CString  | SECEditLangConfig | GetOperators | 
// Retrieves the characters interpreted as operators.
//@rdesc Returns a string containing the operator characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetOperators>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetEscapeCharacters | 
// Sets the characters interpreted as escape characters.
//@parm LPCTSTR  | lpszEscapeChars | Points to a string containing
// the new escape characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetEscapeCharacters>


//@doc SECEditLangConfig
//@mfunc CString  | SECEditLangConfig | GetEscapeCharacters | 
// Retrieves the characters interpreted as escape characters.
//@rdesc Returns a string containing the current escape characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetEscapeCharacters>

//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetWhitespace | 
// Sets the characters that are interpreted as white space.
//@parm LPCTSTR  | lpszWhitespace | Points to a string containing
// white space characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetWhitespace>


//@doc SECEditLangConfig
//@mfunc CString  | SECEditLangConfig | GetWhitespace | 
// Retrieves the characters interpreted as white space.
//@rdesc Returns a string containing the current white space characters.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetWhitespace>


//@doc SECEditLangConfig
//@mfunc int  | SECEditLangConfig | GetTabSize | 
// Retrieves the number of columns the tab key advances the cursor.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetTabSize>


//@doc SECEditLangConfig
//@mfunc int  | SECEditLangConfig | SetTabSize | 
// Sets the number of columns the tab key advances the cursor.
//@parm const int  | nTabSize | Tab key advance.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetTabSize>

//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetAutoIndent | 
// Queries the enablement of auto-indent.
//@rdesc Returns non-zero if auto-indent is enabled; otherwise 0.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetAutoIndent>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetAutoIndent | 
// Enables auto-indent.  Auto-indent places the cursor on the same
// column as the first non-white character of the current line when
// a new line is created by pressing the \<Enter\> key.
//@parm const BOOL  | bAutoIndent | If non-zero, enables auto-indent.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetAutoIndent>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetMatchCase | 
// Queries the enablement of keyword case matching.
//@rdesc Returns non-zero if keywords are matched in a 
// case sensitive manner; otherwise 0.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetMatchCase>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetMatchCase | 
// Enables keyword case matching.
//@parm BOOL  | bMatchCase | If non-zero, enables case
// matching for keywords.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetMatchCase>


//@doc SECEditLangConfig
//@mfunc CString  | SECEditLangConfig | GetFontFaceName | 
// Retrieves the name of the current font.
// @rdesc Returns a string with the current font face name.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetFontFaceName>


//@doc SECEditLangConfig
//@mfunc  void | SECEditLangConfig | SetFontFaceName | 
// Sets the current font.
//@parm LPCTSTR  | lpszFaceName | Points to a string containing
// the font name to set.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontFaceName>


//@doc SECEditLangConfig
//@mfunc int  | SECEditLangConfig | GetFontSize | 
// Retrieves the current font size.
//@rdesc Returns the point size for the current font.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetFontSize>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetFontSize | 
// Sets the current font size.
//@parm int  | nFontSize | The new font point size.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontSize>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetFontItalic | 
//  Queries the enablement of italic font.
//@rdesc Returns non-zero if the current font is italic.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetFontItalic>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetFontItalic | 
// Enables italic font.
//@parm BOOL  | bFontItalic | If non-zero, sets the font
// to be italic.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontItalic>


//@doc SECEditLangConfig
//@mfunc BOOL  | SECEditLangConfig | GetFontBold | 
// Queries the enablement of bold font.
//@rdesc Returns non-zero if the current font is bold.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetFontBold>


//@doc SECEditLangConfig
//@mfunc void  | SECEditLangConfig | SetFontBold | 
// Enables bold font.
//@parm BOOL  | bFontBold | If non-zero, enables bold font.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontBold>


//@doc SECEditLangConfig
//@mfunc SECEditColorInfo*  | SECEditLangConfig | GetColorInfo | 
// Retrieves color group information for a given color group.
//@parm int  | nIndex | Index for the given color group.
//@rdesc Returns a pointer to a SECEditColorInfo object corresponding
// to the given color group.
//@comm This is an implementation of the <c ISECEditLangConfig> interface.
//@xref <c SECEditLangConfig>

//@doc SECEditLangConfig
//@mdata static Manager  | SECEditLangConfig | m_manager | The language
// configuration manager.  The manager keeps track of all language configuration
// objects.  All SECEditLangConfig objects have a static reference to this singleton
// object.
//@xref <c SECEditLangConfig>

//@doc SECEditLangConfig
//@mdata CString  | SECEditLangConfig | m_strLangId | The identifier for this 
// language configuration.  Each language configuration is identified by a
// unique string.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::SetLangId> <mf SECEditLangConfig::SetLangId>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bShowWhitespace | Indicates whether white space 
// is displayed as visible characters. 
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetShowWhitespace> <mf SECEditLangConfig::SetShowWhitespace>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bReplaceTabs | Indicates whether tab 
// characters are replaced with spaces.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetReplaceTabs> <mf SECEditLangConfig::SetReplaceTabs>

//@doc SECEditLangConfig
//@mdata BOOL | SECEditLangConfig | m_bVirtualWhitespace | Indicates whether virtual 
// whitespace is enabled.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetVirtualWhitespace> <mf SECEditLangConfig::SetVirtualWhitespace>

//@doc SECEditLangConfig
//@mdata CString  | SECEditLangConfig | m_strOperators | The recognized operator characters.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetOperators> <mf SECEditLangConfig::SetOperators>

//@doc SECEditLangConfig
//@mdata CString  | SECEditLangConfig | m_strWhitespace | The recognized white space characters.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetWhitespace> <mf SECEditLangConfig::SetWhitespace>

//@doc SECEditLangConfig
//@mdata int  | SECEditLangConfig | m_nTabSize | The number of space characters that equals 
// one tab character.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetTabSize> <mf SECEditLangConfig::SetTabSize>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bAutoIndent | Indicates whether auto-indent is enabled.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetAutoIndent> <mf SECEditLangConfig::SetAutoIndent>

//@doc SECEditLangConfig
//@mdata CString  | SECEditLangConfig | m_strFontFaceName | The current font face name.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontFaceName> <mf SECEditLangConfig::SetFontFaceName>

//@doc SECEditLangConfig
//@mdata int  | SECEditLangConfig | m_nFontSize | The current font size in points.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontSize> <mf SECEditLangConfig::SetFontSize>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bFontItalic | The font italic state.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontItalic> <mf SECEditLangConfig::SetFontItalic>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bFontBold | The font bold state.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetFontBold> <mf SECEditLangConfig::SetFontBold>

//@doc SECEditLangConfig
//@mdata SECEditCharacterFlags  | SECEditLangConfig | m_KWStartChars | 
// Special characters that can begin a keyword.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetKWCharacters> <mf SECEditLangConfig::SetKWCharacters>

//@doc SECEditLangConfig
//@mdata SECEditCharacterFlags  | SECEditLangConfig | m_KWEndChars | 
// Special characters that can end a keyword.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetKWCharacters> <mf SECEditLangConfig::SetKWCharacters>

//@doc SECEditLangConfig
//@mdata SECEditCharacterFlags  | SECEditLangConfig | m_KWMiddleChars |
// Special characters that can be present within a keyword.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetKWCharacters> <mf SECEditLangConfig::SetKWCharacters>

//@doc SECEditLangConfig
//@mdata SECEditCharacterFlags  | SECEditLangConfig | m_KWDelimiters |
// Characters that delimit keywords.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetKWCharacters> <mf SECEditLangConfig::SetKWCharacters>

//@doc SECEditLangConfig
//@mdata SECEditCharacterFlags  | SECEditLangConfig | m_KWOperators |
// Characters that are operator characters.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetKWCharacters> <mf SECEditLangConfig::SetKWCharacters>

//@doc SECEditLangConfig
//@mdata SECEditColorInfoArray  | SECEditLangConfig | m_arrColorInfo | 
// This array holds SECEditColorInfo objects which contain color information 
// associated with each color group.
//@xref <c SECEditLangConfig> <c SECEditColorInfo> <md SECEditLangConfig::m_GroupColor> <md SECEditLangConfig::m_KeywordList>

//@doc SECEditLangConfig
//@mdata unsigned short  | SECEditLangConfig | m_arrDefColors | Array of default 
// color indices.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetDefaultColor> <mf SECEditLangConfig::GetDefaultIndex>

//@doc SECEditLangConfig
//@mdata BOOL  | SECEditLangConfig | m_bMatchCase | 
// Indicates whether keyword case matching is enabled.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetMatchCase> <mf SECEditLangConfig::SetMatchCase>

//@doc SECEditLangConfig
//@mdata CMapStringToString  | SECEditLangConfig | m_KeywordCaseList |
// This is a map of keywords in lowercase for case insensitive searching.  Each lowercase 
// keyword maps to its case sensitive keyword counterpart.  The case sensitive keywords are mapped to
// the colors they are rendered with in the m_KeywordList map.
//@xref <c SECEditLangConfig> <md SECEditLangConfig::m_KeywordList>

//@doc SECEditLangConfig
//@mdata CString  | SECEditLangConfig | m_strEscapeCharacters | The recognized escape characters.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::GetEscapeCharacters> <mf SECEditLangConfig::SetEscapeCharacters>

//@doc SECEditLangConfig
//@mdata CMap\<CString, LPCTSTR, unsigned short, unsigned short\>  | SECEditLangConfig | m_KeywordList | 
// A map of keywords to the indexes in the m_arrColorInfo array, which corresponds to the color
// information used to render each keyword.
//@xref <c SECEditLangConfig> <md SECEditLangConfig::m_KeywordCaseList> <md SECEditLangConfig::m_arrColorInfo>

//@doc SECEditLangConfig
//@mdata SECEditKeywordInfoMap  | SECEditLangConfig | m_TokenKeyList | 
//  A map of special token-based keywords, such as comments or quotes.
//@xref <c SECEditLangConfig>

//@doc SECEditLangConfig
//@mdata SECEditColorGroupMap  | SECEditLangConfig | m_GroupColor | 
// A map of the color group name strings to their corresponding indexes into the m_arrColorInfo array.
//@xref <c SECEditLangConfig> <md SECEditLangConfig::m_arrColorInfo>

//@doc SECEditLangConfig
//@mdata ULONG  | SECEditLangConfig | m_ulRefCount | Reference count value for this object.
//@xref <c SECEditLangConfig> <mf SECEditLangConfig::AddRef>

// adinsert AutoDuck insertion point for SECEditLangConfig 

//@doc SECEditLangConfig 
//@class The SECEditLangConfig provides access to settings that make up what is 
// what is referred to as a language configuration.  A language configuration 
// constitutes the information to provide the proper syntax coloring for a given 
// programming language (e.g., C++, J++, VBScript, etc.).  This includes a list of 
// keywords, operators, delimiters, and what colors and fonts they should be rendered with.
//
// This object derives from teh ISECEditLangConfig interface, through which most other
// other objects will interact with the object.  SECEditLangConfig objects are
// observed by the SECEdit model object (using the subject-observer 
// design pattern) .  The model is in turn observed by the viewport, which must reflect
// changes in the model (including language configuration changes) to the user.
//@xref <c SECEditLangConfig> <c SECEdit> <c SECEditViewport>
//@base public | CObject
//@base public | ISECEditLangConfig
class SECEditLangConfig : public CObject, public ISECEditLangConfig
{
	DECLARE_SERIAL(SECEditLangConfig)

	//////////////////////////////////////////////////////////////////////
	// Friend classes - Readers and writers are tightly coupled helper
	// classes that may be given access to the internal details of
	// this class
	friend class SECEditLangConfigIniReader;
	friend class SECEditLangConfigIniWriter;
	friend class SECEditLangConfigRegReader;
	friend class SECEditLangConfigRegWriter;
	friend class SECEditLangConfigBinReader;
	friend class SECEditLangConfigBinWriter;
	friend class SECEditLangConfigResReader;



// Nested helper classes
public:

	interface Reader
	{
		virtual BOOL Read(SECEditLangConfig* pObj) = 0;
		//@cmember
		/* Add a reference to this object. */
		virtual ULONG STDMETHODCALLTYPE AddRef() = 0;

		//@cmember
		/* Release a reference to this object. */
		virtual ULONG STDMETHODCALLTYPE Release() = 0;
	};

	interface Writer
	{
		virtual BOOL Write(SECEditLangConfig* pObj) = 0;
		//@cmember
		/* Add a reference to this object. */
		virtual ULONG STDMETHODCALLTYPE AddRef() = 0;

		//@cmember
		/* Release a reference to this object. */
		virtual ULONG STDMETHODCALLTYPE Release() = 0;
	};

	class Manager
	{
	public:
		Manager();
		virtual ~Manager();
		BOOL RegisterLanguage(LPCTSTR lpszLanguage, Reader* pReader, Writer* pWriter);
		void GetLanguageList(CStringList& strList);
		SECEditLangConfig* GetLanguage(LPCTSTR lpszLanguage);
		void SetLanguage(LPCTSTR lpszLanguage, SECEditLangConfig* pLangConfig);
		BOOL ReadLanguage(LPCTSTR lpszLanguage);
		BOOL WriteLanguage(LPCTSTR lpszLanguage);

	protected:
		CMap<CString, LPCTSTR, SECEditLangConfig*, SECEditLangConfig*> m_LangConfigMap;
		CMap<CString, LPCTSTR, Reader*, Reader*> m_LangReaderMap;
		CMap<CString, LPCTSTR, Writer*, Writer*> m_LangWriterMap;
	};

// @access Construction / initialization
public:
	
	//@cmember
	/* Constructor. */
	SECEditLangConfig();
	
	virtual ~SECEditLangConfig();

// Attributes
protected:

// Operations
public:

	//@access ISECEditLangConfig interface
	
	//@cmember
	/* Queries the enablement of auto-indent. */
	virtual BOOL GetAutoIndent() const
		{ return m_bAutoIndent; }

	//@cmember
	/* Retrieves color group information. */
	SECEditColorInfo* GetColorInfo(int nIndex)
		{ return m_arrColorInfo[nIndex]; }
	
	//@cmember
	/* todo Add your Intellisense compatible description here */
	int GetColorInfoCount()
	{ 
			return static_cast<int>(m_arrColorInfo.GetSize()); 
	}

	//@cmember
	/* Retrieves the number of color groups defined. */
	virtual SECEditColorInfo* GetDefaultColorInfo(unsigned short nDefGroupID);

	//@cmember
	/* todo Add your Intellisense compatible description here */
	virtual unsigned short GetDefaultIndex(unsigned short nDefGroupID);

	SECEditColorInfoArray* GetEditFontArrayPtr()
		{ return  &m_arrColorInfo; }

	//@cmember
	/* Queries the enablement of bold font. */
	virtual BOOL GetFontBold()
		{ return FALSE; /*return m_bFontBold;*/ }
	
	//@cmember
	/* Retrieves the current font. */
	virtual CString GetFontFaceName()
		{ return m_strFontFaceName; }
	
	//@cmember
	/* Queries the enablement of italic font. */
	virtual BOOL GetFontItalic()
		{ return FALSE; /*return m_bFontItalic;*/ }
	
	//@cmember
	/* Retrieves the current font size. */
	virtual int GetFontSize()
		{ return m_nFontSize; }
	
	//@cmember
	/* Retrieves the identifier for this language configuration.  */
	virtual CString GetLangId() 
		{ return m_strLangId; }

	//@cmember
	/* todo Add your Intellisense compatible description here */
	virtual BOOL GetMatchCase()
		{ return m_bMatchCase; }

	//@cmember
	/* Queries the enablement of tab replacment with spaces. */
	virtual BOOL GetReplaceTabs()
		{ return m_bReplaceTabs; }

	//@cmember
	/* todo Add your Intellisense compatible description here */
	virtual BOOL GetShowWhitespace()
		{ return m_bShowWhitespace; }

	//@cmember
	/* Examines a string for keywords. */
	virtual SECEditKeywordInfo* GetSpecialKeyword(LPCTSTR lpszStartChars, int nLength, int nTokenLength, SECEditKeywordType keytype = secKT_All);

	//@cmember
	/* Retrieves a list of keywords. */
	virtual void GetSpecialKeywords(SECEditKeywordInfoList& keylist, SECEditKeywordType keytype = secKT_All);

	/* Retrieve a list of the simple keywords for use in regexp matching and HTML output */
	virtual void GetSimpleKeywords(CList<CString,CString&>& wordlist);

	//@cmember
	/* todo Add your Intellisense compatible description here */
	virtual int GetTabSize() const
		{ return m_nTabSize; }

	//@cmember
	/* Queries the enablement of virtual whitespace. */
	virtual BOOL GetVirtualWhitespace()
		{ return m_bVirtualWhitespace; }

	//@cmember
	/* Compares a string against the list of keywords. */
	virtual int IsKeyword(LPCTSTR lpszKeyword, int nLength, unsigned short& nOffset);

	//@cmember
	/* Queries whether a character is a token keyword character. */
	virtual BOOL IsKWCharacter(unsigned int nChar, SECEditKWChars kwchars);

	//@cmember
	/* Enables auto-indent. */
	virtual void SetAutoIndent(const BOOL bAutoIndent)
		{ m_bAutoIndent = bAutoIndent; }

	//@cmember
	/* Enables bold font. */
	virtual void SetFontBold(BOOL bFontBold)
		{ m_bFontBold = bFontBold; }

	//@cmember
	/* Sets the current font. */
	virtual  void SetFontFaceName(LPCTSTR lpszFaceName)
		{ m_strFontFaceName = lpszFaceName; }

	//@cmember
	/* Enables italic font. */
	virtual void SetFontItalic(BOOL bFontItalic)
		{ m_bFontItalic = bFontItalic; }

	//@cmember
	/* Sets the current font size. */
	virtual void SetFontSize(int nFontSize)
		{ m_nFontSize = nFontSize; }

	//@cmember
	/* Sets token based keyword characters. */
	virtual void SetKWCharacters(LPCTSTR lpszChars, SECEditKWChars kwchars, BOOL bReplaceAll = FALSE );

	//@cmember
	/* Sets the identifier of this language configuraion. */
	virtual void SetLangId(LPCTSTR lpszLangId)
		{
		ASSERT(lpszLangId);
		m_strLangId = lpszLangId;
		}

	//@cmember
	/* Enables keyword case matching. */
	virtual void SetMatchCase(BOOL bMatchCase)
		{ m_bMatchCase = bMatchCase; }

	//@cmember
	/* Enables replacing tab keys with spaces. */
	virtual void SetReplaceTabs(BOOL v)
		{ m_bReplaceTabs=v; }

	//@cmember
	/* Enables the display of white space using visible characters. */
	virtual void SetShowWhitespace(BOOL v)
		{m_bShowWhitespace=v;}

	//@cmember
	/* Sets the number of columns the tab key advances the cursor. */
	virtual int SetTabSize(const int nTabSize)
		{ m_nTabSize = nTabSize; return m_nTabSize;	}

	//@cmember
	/* Enables virtual whitespace in the editor. */
	virtual void SetVirtualWhitespace(BOOL v)
		{ m_bVirtualWhitespace=v;}
	
	BEGIN_GUID_MAP(SECEditLangConfig)
		GUID_ENTRY(sfl::ISubject)
		GUID_ENTRY(sfl::IQueryGuid)
		GUID_ENTRY(sfl::IRefCount)
	END_GUID_MAP

	//@cmember
	/* Add a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE AddRef();

	//@cmember
	/* Release a reference to this object. */
	virtual ULONG STDMETHODCALLTYPE Release();

	//@access ISubject interface

	//@cmember
	/* Adds a observer to the list of dependents on this object.  When a change in state occurs, all observers are notified.*/
	virtual void AddObserver(sfl::IObserver* pObserver);

	//@cmember
	/* The dependent identified by the argument is removed from this objects list of dependents*/
	virtual void RemoveObserver(sfl::IObserver* pObserver);

	//@cmember
	/* All objects dependent on this object are sent a notification indicating what aspect of this object has changed*/
	virtual void UpdateAllObservers(sfl::IObserver* pObserver = NULL, sfl::IMessage* pMsg = NULL);

	//@access Persistence

	//@cmember
	/* todo Add your Intellisense compatible description here */
	virtual void Serialize(CArchive& ar);

public:
	//@access Language registration	
	
	//@cmember
	/* Associates reader and writer object to a language identifier. */
	static BOOL RegisterLanguage(LPCTSTR lpszLanguage, Reader* pReader, Writer* pWriter);

	//@cmember
	/* Retrieves a list of language identifiers. */
	static void GetLanguageList(CStringList& strList);

	//@cmember
	/* Retrieves an language configuration associated with an identifier. */
	static SECEditLangConfig* GetLanguage(LPCTSTR lpszLanguage);

	//@cmember
	/* Sets the language configuration for a given identifier. */
	static void SetLanguage(LPCTSTR lpszLanguage, SECEditLangConfig* pLangConfig);

	//@cmember
	/* Reads a language configuarion. */
	static BOOL ReadLanguage(LPCTSTR lpszLanguage);

	//@cmember
	/* Persists a language configuration. */
	static BOOL WriteLanguage(LPCTSTR lpszLanguage);

	// Lang Registration Helpers

	static Reader* GetIniRegReader(LPCTSTR lpszFilename, LPCTSTR lpszRegKey);
	static Reader* GetBinRegReader(LPCTSTR lpszFilename, LPCTSTR lpszRegKey);
	static Reader* GetResRegReader(UINT nResId, LPCTSTR lpszRegKey);
	static CString GetCurrentDir();

	// Public implementation
	virtual void Clear();
	virtual void SetDefaults();
// Implementation
protected:
	BOOL LookupColorGroup(const int nColorIdx, CString& strColorGroup);
	void PopulateCaseKeywordMap();
	void SetAlphaSpecialKeywords();

protected:

	//@access Protected data members
	
	//@cmember
	/* The singleton language configuration manager. */
	static Manager m_manager;
	
	//@cmember
	/* The identifier for this language configuration. */
	CString m_strLangId;

	//@cmember
	/* Reference count value. */
	ULONG m_ulRefCount;

	//@access Editor Settings

	//@cmember
	/* Indicates whether white space is displayed as visible characters. */
	BOOL m_bShowWhitespace;

	//@cmember
	/* Indicates whether tab characters are replaced with spaces. */
	BOOL m_bReplaceTabs;

	//@cmember
	/* Indicates whether virtual whitespace is enabled. */
	BOOL m_bVirtualWhitespace;

	//@cmember
	/* The number of space characters that equals one tab character.  */
	int m_nTabSize;

	//@cmember
	/* Indicates whether auto-indent is enabled. */
	BOOL m_bAutoIndent;

	//@cmember
	/* Indicates whether keyword case matching is enabled. */
	BOOL m_bMatchCase;

	//@access Font Settings

	//@cmember
	/* The current font face name. */
	CString m_strFontFaceName;

	//@cmember
	/* The current font size in points. */
	int m_nFontSize;

	//@cmember
	/* The font italic state. */
	BOOL m_bFontItalic;

	//@cmember
	/* The font bold state. */
	BOOL m_bFontBold;

	//@access Language Defitnion
	
	//@cmember
	/* A map of simple keywords. */
	CMap<CString, LPCTSTR, unsigned short, unsigned short> m_KeywordList;

	/* An array of observers of this object. */
	sfl::CCArray_T<sfl::IObserver*, sfl::IObserver*> m_setObservers;

	//@cmember
	/* Special characters that can begin a keyword. */
	SECEditCharacterFlags m_KWStartChars;

	//@cmember
	/* Special characters that can end a keyword. */
	SECEditCharacterFlags m_KWEndChars;

	//@cmember
	/* Special characters that can be present within a keyword. */
	SECEditCharacterFlags m_KWMiddleChars;
	
	//@cmember
	/* Delimiter characters. */
	SECEditCharacterFlags m_KWDelimiters;

	//@cmember
	/* Operators */
	SECEditCharacterFlags m_KWOperators;


	//@cmember
	/* A map of special (token based) keywords.  */
	SECEditKeywordInfoMap m_TokenKeyList;

	//@cmember
	/* A map of types to colors. */
	SECEditColorGroupMap m_GroupColor;

	//@cmember
	/* Array of color info. */
	SECEditColorInfoArray m_arrColorInfo;

	//@cmember
	/* Array of default color indices. */
	unsigned short m_arrDefColors [4];

	//@cmember
	/* Map of case insensitive keywords. */
	CMapStringToString m_KeywordCaseList;

	
};

// Writer macros
#define SECEDIT_INI_WRITER(file) (new SECEditLangConfigIniWriter(file))
#define SECEDIT_BIN_WRITER(file) (new SECEditLangConfigBinWriter(file))
#define SECEDIT_REG_WRITER(key)  (new SECEditLangConfigRegWriter(key))

// Reader macros
#define SECEDIT_INI_READER(file)  (new SECEditLangConfigIniReader(file))
#define SECEDIT_BIN_READER(file)  (new SECEditLangConfigBinReader(file))
#define SECEDIT_REG_READER(key)   (new SECEditLangConfigRegReader(key))
#define SECEDIT_RES_READER(resid) (new SECEditLangConfigResReader(resid))

// Composite reader macros
#define SECEDIT_RES_REG_READER(resid, key) (SECEditLangConfig::GetResRegReader(resid, key))
#define SECEDIT_INI_REG_READER(file, key)  (SECEditLangConfig::GetIniRegReader(file, key))
#define SECEDIT_BIN_REG_READER(file, key)  (SECEditLangConfig::GetBinRegReader(file, key))

// Helper to use the current app directory
#define SECEDIT_CURRENT_DIR SECEditLangConfig::GetCurrentDir()
#define SECEDIT_ADD_CURRENT_DIR(x) (CString(SECEditLangConfig::GetCurrentDir() + x))

// Common language reader/writer configurations

// Read and write from an ini configuration file
#define SECEDIT_REGISTER_INI_LANGUAGE(lang, file)\
{\
	SECEDIT_REGISTER_LANGUAGE(lang,\
							  SECEDIT_INI_READER(file),\
							  SECEDIT_INI_WRITER(file))\
}

// Read and write from a bin configuration file
#define SECEDIT_REGISTER_BIN_LANGUAGE(lang, file)\
{\
	SECEDIT_REGISTER_LANGUAGE(lang,\
							  SECEDIT_BIN_READER(file),\
							  SECEDIT_BIN_WRITER(file))\
}

// Read from a resource and then the registry,
// write to the registry
#define SECEDIT_REGISTER_RES_REG_LANGUAGE(lang, file, key)\
{\
	SECEDIT_REGISTER_LANGUAGE(lang,\
							  SECEDIT_RES_REG_READER(file, key),\
							  SECEDIT_REG_WRITER(key))\
}

// Read from an ini and then the registry,
// write to the registry
#define SECEDIT_REGISTER_INI_REG_LANGUAGE(lang, file, key)\
{\
	SECEDIT_REGISTER_LANGUAGE(lang,\
							  SECEDIT_INI_REG_READER(file, key),\
							  SECEDIT_REG_WRITER(key))\
}

// Read from a bin and then the registry,
// write to the registry
#define SECEDIT_REGISTER_BIN_REG_LANGUAGE(lang, file, key)\
{\
	SECEDIT_REGISTER_LANGUAGE(lang,\
							  SECEDIT_BIN_REG_READER(file, key),\
							  SECEDIT_REG_WRITER(key))\
}

// Register Language
#define SECEDIT_REGISTER_LANGUAGE(lang, reader, writer) \
{\
	SECEditLangConfig::Reader* pReader = reader;\
	SECEditLangConfig::Writer* pWriter = writer;\
	SECEditLangConfig::RegisterLanguage(lang, pReader, pWriter);\
	if(pReader)\
		pReader->Release();\
	if(pWriter)\
		pWriter->Release();\
}

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigIniReader 

class SECEditLangConfigIniReader : public SECEditLangConfig::Reader
{
// Constructors/destructor
public:
	SECEditLangConfigIniReader(LPCTSTR lpszFilename);

// Attributes
public:
	CString m_strFilename;
	BOOL m_bClearOnRead;

// Operations
public:
	virtual BOOL Read(SECEditLangConfig* pObj);
	virtual BOOL ReadParser(SECEditLangConfig* pObj);
	virtual BOOL ReadEditing(SECEditLangConfig* pObj);
	virtual BOOL ReadFont(SECEditLangConfig* pObj);
	virtual BOOL ReadColors(SECEditLangConfig* pObj);
	virtual BOOL ReadKeywords(SECEditLangConfig* pObj);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigIniWriter

class SECEditLangConfigIniWriter : public SECEditLangConfig::Writer
{
// Constructors/destructor
public:
	SECEditLangConfigIniWriter(LPCTSTR lpszFilename);

// Attributes
public:
	CString m_strFilename;

// Operations
public:
	virtual BOOL Write(SECEditLangConfig* pObj);
	virtual BOOL WriteParser(SECEditLangConfig* pObj);
	virtual BOOL WriteEditing(SECEditLangConfig* pObj);
	virtual BOOL WriteFont(SECEditLangConfig* pObj);
	virtual BOOL WriteColors(SECEditLangConfig* pObj);
	virtual BOOL WriteKeywords(SECEditLangConfig* pObj);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigBinReader 

class SECEditLangConfigBinReader : public SECEditLangConfig::Reader
{
// Constructors/destructor
public:
	SECEditLangConfigBinReader(LPCTSTR lpszFilename);
	BOOL m_bClearOnRead;

// Attributes
protected:
	CString m_strFilename;

// Operations
public:
	virtual BOOL Read(SECEditLangConfig* pLangConfig);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigBinWriter

class SECEditLangConfigBinWriter : public SECEditLangConfig::Writer
{
// Constructors/destructor
public:
	SECEditLangConfigBinWriter(LPCTSTR lpszFilename);

// Attributes
protected:
	CString m_strFilename;

// Operations
public:
	virtual BOOL Write(SECEditLangConfig* pLangConfig);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigResReader 

class SECEditLangConfigResReader : public SECEditLangConfig::Reader
{
// Constructors/destructor
public:
	SECEditLangConfigResReader(const UINT nResId);
	BOOL m_bClearOnRead;

// Attributes
protected:
	UINT m_nResId;

// Operations
public:
	virtual BOOL Read(SECEditLangConfig* pLangConfig);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigRegReader 
class SECEditLangConfigRegReader : public SECEditLangConfig::Reader
{
// Constructors/destructor
public:
	SECEditLangConfigRegReader(LPCTSTR lpszRegKey);
	BOOL m_bClearOnRead;

// Attributes
protected:
	CString m_strRegKey;

// Operations
public:
	virtual BOOL Read(SECEditLangConfig* pLangConfig);
	virtual BOOL ReadEditing(SECEditLangConfig* pObj);
	virtual BOOL ReadColors(SECEditLangConfig* pObj);
	virtual BOOL ReadFont(SECEditLangConfig* pObj);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

/////////////////////////////////////////////////////////////////////////////
// SECEditLangConfigRegWriter 
class SECEditLangConfigRegWriter : public SECEditLangConfig::Writer
{
// Constructors/destructor
public:
	SECEditLangConfigRegWriter(LPCTSTR lpszRegKey);

// Attributes
protected:
	CString m_strRegKey;

// Operations
public:
	virtual BOOL Write(SECEditLangConfig* pLangConfig);
	virtual BOOL WriteEditing(SECEditLangConfig* pObj);
	virtual BOOL WriteColors(SECEditLangConfig* pObj);
	virtual BOOL WriteFont(SECEditLangConfig* pObj);
	virtual ULONG STDMETHODCALLTYPE AddRef();
	virtual ULONG STDMETHODCALLTYPE Release();
protected:
	ULONG m_ulRefCount;
};

template <class ReaderWriter_T>
class SECEditLangConfigCompositeReaderWriterBase
{
public:

	SECEditLangConfigCompositeReaderWriterBase(){};

	virtual ~SECEditLangConfigCompositeReaderWriterBase()
	{
		// Clear out the list and release any of
		// the reader/writers in it
		ReaderWriter_T* pReaderWriter = NULL;
		while(!m_ReaderWriterList.IsEmpty())
		{
			pReaderWriter = m_ReaderWriterList.GetHead();
			ASSERT(pReaderWriter);
			pReaderWriter->Release();
			pReaderWriter = NULL;
			m_ReaderWriterList.RemoveHead();
		}
	}

	int GetReaderWriterCount() const
	{
		return m_ReaderWriterList.GetCount();
	}

	virtual BOOL AddReaderWriter(ReaderWriter_T* pReaderWriter)
	{
		ASSERT(pReaderWriter);
		if(m_ReaderWriterList.AddTail(pReaderWriter))
		{
			pReaderWriter->AddRef();
			return TRUE;
		}
		else
		{
			return FALSE;
		}
	}

	CTypedPtrList<CPtrList, ReaderWriter_T*> m_ReaderWriterList;
};

class SECEditLangConfigCompositeWriter : 
	public SECEditLangConfigCompositeReaderWriterBase<SECEditLangConfig::Writer>, 
	public SECEditLangConfig::Writer
{
public:
	SECEditLangConfigCompositeWriter()
	{
		m_ulRefCount = 1;
	}

	virtual BOOL Write(SECEditLangConfig* pLangConfig)
	{
		POSITION pos = m_ReaderWriterList.GetHeadPosition();
		BOOL bSuccess = TRUE;
		SECEditLangConfig::Writer* pWriter = NULL;
		while(pos != NULL)
		{
			pWriter = m_ReaderWriterList.GetNext(pos);
			ASSERT(pWriter);
			if(!pWriter->Write(pLangConfig))
			{
				bSuccess &= FALSE;
			}
		}
		return bSuccess;
	}

	virtual ULONG STDMETHODCALLTYPE AddRef()
	{
		return ++m_ulRefCount;
	}

	virtual ULONG STDMETHODCALLTYPE Release()
	{
		ULONG ulRefCount = --m_ulRefCount;
		if(ulRefCount == 0)
		{
			delete this;
		}
		return ulRefCount;
	}
protected:
	ULONG m_ulRefCount;
};

class SECEditLangConfigCompositeReader : 
	public SECEditLangConfigCompositeReaderWriterBase<SECEditLangConfig::Reader>, 
	public SECEditLangConfig::Reader
{
public:
	SECEditLangConfigCompositeReader()
	{
		m_ulRefCount = 1;
	}

	virtual BOOL Read(SECEditLangConfig* pLangConfig)
	{
		POSITION pos = m_ReaderWriterList.GetHeadPosition();
		BOOL bSuccess = TRUE;
		SECEditLangConfig::Reader* pReader = NULL;
		while(pos != NULL)
		{
			pReader = m_ReaderWriterList.GetNext(pos);
			ASSERT(pReader);
			if(!pReader->Read(pLangConfig))
			{
				bSuccess &= FALSE;
			}
		}
		return bSuccess;
	}

	virtual ULONG STDMETHODCALLTYPE AddRef()
	{
		return ++m_ulRefCount;
	}

	virtual ULONG STDMETHODCALLTYPE Release()
	{
		ULONG ulRefCount = --m_ulRefCount;
		if(ulRefCount == 0)
		{
			delete this;
		}
		return ulRefCount;
	}
protected:
	ULONG m_ulRefCount;
};
/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITLANGCONFIG_H__
