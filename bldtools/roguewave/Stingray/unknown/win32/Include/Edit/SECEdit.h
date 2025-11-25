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

#ifndef __SECEDIT_H__
#define __SECEDIT_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEdit.h: interface for the SECEdit class.
//
//////////////////////////////////////////////////////////////////////

#include "SECEditAll.h"

/////////////////////////////
// AutoDuck tag block block for SECEditTextColor

//@doc SECEditTextColor
//@mfunc  | SECEditTextColor | SECEditTextColor | Constructs an SECEditTextColor object.
//@syntax SECEditTextColor();
//@syntax SECEditTextColor(unsigned short nLength, unsigned short nColorInfo);
//@parm unsigned short | nLength | The number of characters to render with the specified color.
//@parm unsigned short | nColorInfo | The color info for rendering characters.
//@xref <c SECEditTextColor>

//@doc SECEditTextColor
//@mdata unsigned short  | SECEditTextColor | m_nLength | The number of characters to render with this color.
//@xref <c SECEditTextColor>

//@doc SECEditTextColor
//@mdata unsigned short  | SECEditTextColor | m_nColorInfo | 
// The color info for rendering characters.
//@xref <c SECEditTextColor>

// adinsert AutoDuck insertion point for SECEditTextColor
//@doc SECEditTextColor
//@class Objects of this class are used to when rendering a line of
// text on a viewport.  The color information stored in this
// object is an index which describes which color group to use to 
// use when rendering characters.
class SECEditTextColor
{
public:
//@access Construction
	
	//@cmember
	/* Constructor. */
	SECEditTextColor()
	{
		m_nLength = 0;
		m_nColorInfo = 0;
	}

	//@cmember
	/* Constructor. */
	SECEditTextColor(unsigned short nLength, unsigned short nColorInfo)
	{
		m_nLength = nLength;
		m_nColorInfo = nColorInfo;
	}

//@access Public data members
	
	//@cmember
	/* The number of characters to render with this color. */
	unsigned short m_nLength;
	
	//@cmember
	/* The color info for rendering characters. */
	unsigned short m_nColorInfo;

};

class SECEditLineColor : public CArray<SECEditTextColor, SECEditTextColor>
{
public:
	SECEditLineColor(){};
	virtual ~SECEditLineColor(){};

	// Methods to walk through the items in this array
	
	// Get the line color and the starting column
	// for a particular character in the color info
	int GetTextColorElement(int nCharOffset, SECEditTextColor* pTextColor) const;

	// Get the length of the color information up to
	// a certain element in the array
	int GetCharLengths(int nElementTo = -1) const;
};

//@doc SECEdit
//@mdata MvcCommand*  | SECEdit | m_pCurrentCommand | Points to the current command.
//@devnote This variable is used internally to determine whether requested model changes are
// the result of command execution vs. api calls.  For api calls, a temporary command is
// generated and then executed so that the command can be placed on the undo stack.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit>

//@doc SECEdit
//@mdata MvcController*  | SECEdit | m_pDragSelf | Indicates to the controller whether 
// text was dropped during.  Set to point to the controller initiating a drag drop so that
// if text is dropped on the same viewport, it will be updated properly.
// a self-source copy.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit>

//@doc SECEdit
//@mdata ISECEditBuffer*  | SECEdit | m_pEditBuffer | Points to the buffer
// containing the text.  This object is accessed only through the <c ISECEditBuffer>
// interface.  The actual object can be replaced with an arbitrary implementations.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit> <c ISECEditBuffer>

//@doc SECEdit
//@mdata SECEditMLCommentArray  | SECEdit | m_MLCommentArray | An array of 
// <c SECEditMLComment> objects which represent the starting and ending positions of
// multiline comments.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit> <c SECEditMLComment> <c SECMLCommentArray>

//@doc SECEdit
//@mdata CTypedPtrArray\<CPtrArray, SECEditLineColor*\>  | SECEdit | m_LineColorArray | 
// The cache of keyword coloring data used when a line is rendered.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit> <c SECEditLineColor>

//@doc SECEdit
//@mdata CTypedPtrArray\<CPtrArray, SECEditItemData*\> | SECEdit | m_ItemDataArray | 
// An array of SECEditItemData object pointers.  The objects they point to contain 
// data pertinent to each line of text.  The objects in this array can also be accessed
// through the typed pointer map, m_ItemDataMap.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit> <c SECEditItemData> <md SECEdit::m_ItemDataMap>

//@doc SECEdit
//@mdata CTypedPtrMap\<CMapPtrToPtr, SECEditItemData*, void*\>  | SECEdit | m_ItemDataMap |
// A map of SECEditItemData object pointers.  The objects they point to contain 
// data pertinent to each line of text.  The objects in this map can also be accessed
// through the typed pointer array, m_ItemDataArray.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.
//@xref <c SECEdit> <c SECEditItemData> <md SECEdit::m_ItemDataArray>

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bSyntaxColoringEnabled |
// Flag indicating if syntax highlighting is enabled for this model
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bModified |
// Flag indicating the modified state of this model's text
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bReadOnly |
// Flag indicating the readonly status of this model's text
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bOverStrike |
// Flag indicating if overstrike mode is enabled
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bGroupCommands |
// Flag indicating whether command grouping is enabled
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata int  | SECEdit | m_nMaxWidth |
// Maximum allowable line length for this model's text lines
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata int  | SECEdit | m_nInvalidIndex |
// Tracks the lines that have been scanned for multiline keyword types
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata SECEditCompositeCommand*  | SECEdit | m_pGroupCommand |
// Pointer to the current group command
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata MvcCommand*  | SECEdit | m_pSaveCommand |
// Pointer to the command that was on the undo stack when this text was saved.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata SECEditFontInfo*  | SECEdit | m_pFontInfo |
// Pointer to the font information for this model's text
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata ISECEditLangConfig*  | SECEdit | m_pLanguage |
// Pointer to the language this model observes.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit
//@mdata BOOL  | SECEdit | m_bForceLineLengthValid |
// Set to TRUE for transient operations in which line length validation
// should not be performed.
//@devnote This member is an internal implementation detail of Objective Edit and
// may be subject to change in future versions.

//@doc SECEdit 
//@class The SECEdit class represents the data model which is 
// manipulated by the controller class (SECEditController) and 
// observed by the viewport class (SECEditViewport, a parent class
// of both SECEditCtrl and SECEditView). Because this class
// derives from MvcTransactionModel, it is capable of undo and redo
// operations.
//
// Actually, the text itself is not stored in the SECEdit model, but
// is stored in SECEditBuffer, which implements the ISECEditBuffer
// interface.
//
// SECEditCtrl objects contain a SECEdit model, whereas SECEditView
// objects simply reference a SECEdit model through a pointer (since 
// multiple views may refer to the same model).
//@base public | MvcTransactionModel
//@base public | CObject
//@xref <c SECEditController> <c SECEditBlockBuffer>
// <c SECEditViewport> <c SECEditCtrl> <c SECEditView> 
class SECEdit : public sfl::MvcTransactionModel, public sfl::IObserver, public CObject
{
public:

	BEGIN_GUID_MAP(SECEdit)
		GUID_ENTRY(sfl::IObserver)
		GUID_CHAIN_ENTRY(MvcTransactionModel)
	END_GUID_MAP

	virtual ULONG STDMETHODCALLTYPE AddRef()
	{
		return MvcTransactionModel::AddRef();
	}

	virtual ULONG STDMETHODCALLTYPE Release()
	{
		return MvcTransactionModel::Release();
	}

//////////////////////////////////////////////////////////////
//@access Creation/Initialization

	//@cmember
	/* Default Constructor. */
	SECEdit();
	
	//@cmember
	/* Initializes the SECEdit model. */
	virtual BOOL Init();
	
	//@cmember
	/* Initializes the SECEdit model. */
	virtual BOOL Init(LPCTSTR lpszLanguage);

	//@cmember
	/* Default Destructor */
	virtual ~SECEdit();

///////////////////////////////////////////////////////////////
//@access Syntax Coloring and Language
public:

	//@cmember
	/* Invokes the language configuration dialog for the current language. */
	virtual BOOL Configure();

	//@cmember
	/* Get the language pointer for this model */
	virtual ISECEditLangConfig* GetLangPtr() const;

	//@cmember
	/* Explicitly set the language for this model */
	virtual void SetLangPtr(ISECEditLangConfig* pILangConfig);
	
	//@cmember
	/* Returns a string with the language this model is using */
	CString GetLangId() const;

	//@cmember
	/* Set the language by name for this model */
	virtual BOOL SetLanguage(LPCTSTR lpszLanguage);

	//@cmember
	/* Indicates if syntax coloring is enabled for this model */
	BOOL GetSyntaxColoring() const;

	//@cmember
	/* Sets the status of syntax coloring for this model */
	void SetSyntaxColoring(BOOL bEnabled);

	//@cmember
	/* Retrieves the font info manager object. */
	virtual SECEditFontInfo* GetFontInfo();

	//@cmember
	/* Sets the font info manager object. */
	virtual void SetFontInfo(SECEditFontInfo* pFontInfo);

	//@cmember
	/* Retrieves the color of the text on the given line. */
	virtual SECEditLineColor* GetLineColor(int nLine);

	//@cmember
	/* Sets the line color for the given line.  */
	virtual SECEditLineColor* SetLineColor(int nLine, int nStartCol = 0);

	//@cmember
	/* Creates the font info manager object. */
	virtual SECEditFontInfo* GetNewFontInfo();

	//@cmember
	/* Sets the syntax coloring for the token given */
	virtual int ColorToken(int nLine,
		           LPCTSTR lpszLine, // Start of current Line
			       LPCTSTR lpszToken, // Text to start of the token
				   int nTokenLength, // Length of the token to check
				   int nLength, // Length from the token start to the line end
				   unsigned short& nWhiteLength, // Whitelength before this token, [in/out]
				   SECEditLineColor* pLineColor); // Linecolor for this line

	//@cmember
	/* Sets the syntax coloring for the keyword given */
	virtual int ColorKeyword(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
				     LPCTSTR lpszToken, // Text to start of the token
				     int nTokenLength, // Length of the token to check
				     int nLength, // Length from the token start to the line end
				     unsigned short& nWhiteLength, // Whitelength before this token, [in/out]
				     SECEditLineColor* pLineColor); // Linecolor for this line

	//@cmember
	/* Sets the syntax coloring for the token keyword given */
	virtual int ColorTokenKw(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
			         LPCTSTR lpszToken, // Text to start of the token
					 int nTokenLength,
			         int nLength, // Length from the token start to the line end
			         unsigned short& nWhiteLength, // Whitelength before this token, [in/out]
			         SECEditLineColor* pLineColor); // Linecolor for this line

	//@cmember
	/* Sets the syntax coloring for the operator given */
	virtual int ColorOperatorKw(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
			         LPCTSTR lpszToken, // Text to start of the token
					 int nTokenLength,
			         int nLength, // Length from the token start to the line end
			         unsigned short& nWhiteLength, // Whitelength before this token, [in/out]
			         SECEditLineColor* pLineColor); // Linecolor for this line

	//@cmember
	/* Determines of the token passed begins a token keyword */
	virtual SECEditKeywordInfo* IsTokenKw(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
					 LPCTSTR lpszToken, // Text to start of the token
					 int nTokenLength,
					 int nLength, // Length from the token start to the line end
					 SECEditKeywordType keytype/* = secKT_All */) const;

	//@cmember
	/* Sets the syntax coloring for the multiline token keyword passed */
	virtual int ColorTokenKwML(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
			         LPCTSTR lpszToken, // Text to start of the token
			         int nLength, // Length from the token start to the line end
			         SECEditLineColor* pLineColor, // Linecolor for this line
			         SECEditKeywordInfo* pInfo); // Whitelength before this token, [in/out]

	//@cmember
	/* Sets the syntax coloring for the single line token keyword passed */
	virtual int ColorTokenKwSL(int nLine,
		             LPCTSTR lpszLine, // Start of current Line
			         LPCTSTR lpszToken, // Text to start of the token
			         int nLength, // Length from the token start to the line end
			         SECEditLineColor* pLineColor, // Linecolor for this line
			         SECEditKeywordInfo* pInfo); // Whitelength before this token, [in/out]

	//@cmember
	/* Sets the syntax coloring for the block of non colored text prior to a colored block */
	virtual void FillWhiteLength(SECEditLineColor* pLineColor, unsigned short& nWhiteLength);

	//@cmember
	/* Finds the end of the token keyword passed */
	virtual SECEditLineCol FindTokenKwEnd(SECEditLineCol lcStart, SECEditKeywordInfo* pInfo) const;

	//@cmember
	/* Clears the syntax coloring cache and causes visible lines to be recolored */
	void ResetKeywordColoringCache();

	//@cmember
	/* Parses for the end of a keyword. */
	LPCTSTR EndKeyword(LPCTSTR lpszText, int nLength) const;
	
	//@cmember
	/* Compares given string to the list of keywords. */
	virtual int IsKeyword(LPCTSTR lpszKeyword, int nKeywordLength, unsigned short& nOffset) const;
	
	//@cmember
	/* Searches for the given single line keyword (e.g., comments, quotes, and operators).  */
	virtual BOOL FindSLComment(int nLine, int& nStartCol, int& nEndCol) const;
		
	//@cmember
	/* Tests whether the given text position is located in a single line comment. */
	virtual BOOL IsLineColInSLComment(const SECEditLineCol& lc, int* pStartCol = NULL, int* pEndCol = NULL) const;
	
	//@cmember
	/* Colors all Multiline keywords in lcpBlock. */
	BOOL ColorMLComments(const SECEditLineColPair& lcpBlock);

///////////////////////////////////////////////////////
//@access Text Document

	//@cmember
	/* Creates the edit buffer containing the text for the model. */
	virtual ISECEditBuffer* GetNewEditBuffer();
	
	//@cmember
	/* Tests the model for the modified state. */
	BOOL IsModified() const;

	//@cmember
	/* Sets the modified state of the model. */
	void SetModified(BOOL bModified = TRUE);

	//@cmember
	/* Tests the overstrike state. */
	BOOL GetOverStrike() const;

	//@cmember
	/* Sets or clears the overstrike state.   */
	void SetOverStrike(BOOL bOverStrike);
	
	//@cmember
	/* Tests the read-only state. */
	virtual BOOL GetReadOnly() const;

	//@cmember
	/* Sets the read-only state. */
	void SetReadOnly(BOOL bReadOnly = TRUE);

	//@cmember
	/* Returns the default character set in use by this model*/
	unsigned char GetDefaultCharset() const;

	//@cmember
	/* Returns a SECEditLineCol just after the last character in the document */
	SECEditLineCol GetDocEnd() const;
	
	//@cmember
	/*  Retrieves the linebreak character if one exists. */
	CString GetLineBreakChar() const;

	//@cmember
	/* Retrieves a visible character that represents white space. */
	virtual TCHAR GetWhitespaceChar(BOOL bTabChar = FALSE) const;

	//@cmember
	/* Set to TRUE for transient operations in which line length validation
	   should not be performed */
	BOOL m_bForceLineLengthValid;

	//@cmember
	/* Serializes the Text and the Language name of this SECEdit*/
	virtual void Serialize(CArchive& ar);

	//@cmember
	/* Serializes the text only of this SECEdit */
	virtual void SerializeText(CArchive& ar);

	//@cmember
	/* Serializes the Language Name only of this SECEdit */
	virtual void SerializeLang(CArchive& ar);

	//@cmember
	/* Places a copy of all of the text of this SECEdit into the CString reference parameter */
	void GetEditText(CString& strEditText) const;

	//@cmember
	/* Sets the text of this SECEdit to the given text and clears the undo buffers */
	void SetEditText(LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Reads in text from a file. */
	virtual BOOL ReadFile(LPCTSTR lpszPathName);
	

	//@cmember CWang005
	//Error Handler for ReadFile
	virtual void ReadFileFail();

	//@cmember
	/* Saves the current text to a file.  */
	virtual BOOL SaveFile(LPCTSTR lpszPathName);

	/*use the regexpp library to output a file marked up as HTML.*/
	virtual BOOL SaveHTMLFile(LPCTSTR lpszPathName,LPCTSTR lpszFontName=_T("DEFAULT"));


	//@cmember
	/* Helper method for loading data from a file. */
	BOOL AppendFileData(LPSTR lpszText, UINT nBytes, int& nLine, int& nCol);
	
	//@cmember
	/* Retrieves the width of an expanded tab stop in logical units. */
	int GetTabStops(SECEditFontInfo* pFontInfo) const;
	
	//@cmember
	/* Inserts text into the the text buffer at the specified position. */
	virtual BOOL Insert(int nLine, int nCol, LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Inserts text into the the text buffer at the specified position. */
	virtual BOOL Insert(SECEditLineColPair& lcpInsertBlock, LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Converts the given column offset on a line to an actual offset.  */
	virtual int ConvertColumn(int nCol, BOOL bConversionType, LPCTSTR lpszLine, int *pScreenCol = NULL) const;

	//@cmember
	/* Converts the given column offset on a line to an actual offset.  */
	virtual int ConvertColumn(int nCol, BOOL bConversionType, int nLine, int *pScreenCol = NULL) const;

	//@cmember
	/* Return a string that would fill the requestd amount of whitespace */
	virtual CString PadSpaces(int nSpaces, SECEditLineCol lcSpace = SECEditLineCol(0, 0), BOOL bUseDefault = TRUE) const;

	//@cmember
	/* Return the number of spaces a tab stop at this location would require */
	virtual int GetTabSpaces(SECEditLineCol lc) const;

	//@cmember
	/* Clears the block of text specified by the given positions. */
	virtual BOOL ClearTextBlock(int nStartLine, int nStartCol, int nEndLine, int nEndCol);

	//@cmember
	/* Retrieves the block of text between by two positions. */
	virtual int GetTextBlock(LPCTSTR& lpszBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1) const;

	//@cmember
	/* Retrieves the block of text between by two positions. */
	virtual BOOL GetTextBlock(CString& strBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1) const;

	//@cmember
	/* Sets the modified flag.  */
	virtual void UpdateModifiedFlag();

	//@cmember
	/* Locates text in the text buffer. */
	virtual int FindText(int nLine,
						 int nCol,
						 int& nResultLine,
						 int& nResultCol,
						 LPCTSTR lpszText,
						 BOOL bDown,
						 BOOL bWrapAround,
						 BOOL bMatchCase,
						 BOOL bMatchWholeWord,
						 BOOL bRegularExpression,
						 int nStopLine = -1,
						 int nStopCol = -1) const;

public:

	//@cmember
	/* Find a character in a string. */
	LPCTSTR FindNextChar(LPCTSTR lpszText, TCHAR chFind, int nLength = -1) const;

	//@cmember
	/* Find a string in a string. */
	LPCTSTR FindNextString(LPCTSTR lpszText, LPCTSTR lpszFind, int nLength = -1, BOOL bMatchCase = TRUE) const;

	//@cmember
	/* Return the type of the given character */
	SECEditCharType GetCharType(unsigned int nChar, BOOL bReturnWhitespace = FALSE) const;
	
	//@cmember
	/* Clears the undo state of the transaction model. */
	void FreeUndoBuffers();
	
	//@cmember
	/* Initializes the font info for the model. */
	virtual void InitFontInfo();
	
	//@cmember
	/* Inserts a tab or spaces to the text data. */
	virtual BOOL InsertTab(int nLine, int nCol);
	
	//@cmember
	/* Converts an index position into line and column. */
	BOOL LineColFromChar(int nIndex, int& nLine, int& nCol) const;
	
	//@cmember
	/* Converts a line and column position into a virtual text index. */
	int LineIndex(int nLine, int nCol = 0) const;

	//@cmember
	/* Validates the lengths and optionally breaks any lines that are too long in the given range */
	virtual BOOL EnforceLineLengths(BOOL bEnforce = TRUE, int nStartLine = 0, int nEndLine = -1);

	//@cmember
	/* Creates a command objects for insert commands. */
	virtual sfl::MvcCommand* ProcessInsert(SECEditLineColPair& lcpInsertBlock);

	//@cmember
	/* Scans lines in the given block to enforce the max length rule */
	BOOL EnforceMaxLineLength(SECEditLineColPair& lcpBlock, SECEditCompositeCommand* pCmd, int nFirstLineInsert = -1);

	//@cmember
	/* Updates the state of the model to accomodate the effect of the given command */
	void UpdateCmds(SECEditCommand* pCmd);

	//@cmember
	/* Points to the current command. */
	sfl::MvcCommand* m_pCurrentCommand;
	
	//@cmember
	/* Indicates a self-source copy to the controller. */
	sfl::MvcController* m_pDragSelf;


/////////////////////////////////////////////////////////////////
//@access Undo/Redo
public:

	//@cmember
	/* Performs an undo operation on the last command. */
	virtual sfl::MvcCommand* Undo();

	//@cmember
	/* Performs a redo on a command that has been undone. */
	virtual sfl::MvcCommand* Redo();
	
	//@cmember
	/* Test the command grouping state.   */
	BOOL GetUndoGroup() const;
	
	//@cmember
	/* Groups commands as they are executed so they can be undone as a singleton. */
	virtual void SetUndoGroup(BOOL bGroupCommands);
	
	//@cmember
	/* Removes the top command from the undo stack. */
	sfl::MvcCommand* RemoveTopUndoCmd();
	
	//@cmember
	/* Merges the given command with the top command on the undo stack. */
	virtual void MergeUndoCommand(SECEditCommand* pCmd, BOOL bNewCmdFirst);
	
	//@cmember
	/* Logs the given command. */
	virtual BOOL Log(sfl::MvcCommand* pCmd);

/////////////////////////////////////////////////////////////////
//@access Line
public:

	//@cmember
	/* Retrieves the text on a given line. */
	virtual int GetLine(int nLine, CString& strLine, LPCTSTR& lpszLine) const;

	//@cmember
	/* Retrieves the length of a given line. */
	int GetLineLength(int nLine) const;

	//@cmember
	/* Retrieves the number of visible characters on a given line. */
	virtual int GetLineVisibleLength(int nLine) const;

	//@cmember
	/* Tests the validity of a given line and column pair. */
	virtual BOOL IsLineColValid(int nLine, int nCol, BOOL bVirtualSpace = FALSE) const;

	//@cmember
	/* Tests whether a byte splits a multibyte character. */
	virtual int DoesSplitMBCS(int nLine, int nCol, BOOL bVirtualSpace = FALSE) const;

	// Helper for DoesSplitMBCS
	static int DoesSplitMBCS(LPCTSTR lpszText, int nCol);

	//@cmember
	/* Retrieves the number of lines in the text. */
	int GetLineCount() const;

	//@cmember
	/* Gets the zero-based line number of the last text line. */
	int GetLastLine() const;
	
	//@cmember
	/* Returns the character that signals the end of a line. */
	CString GetLineEnd() const;

	//@cmember
	/* Retrieves the maximum possible width of a line. */
	virtual int GetMaxWidth() const;

	//@cmember
	/*  Tests the line for the presence of exclusively white space. */
	virtual BOOL IsLineWhiteSpace(int nLine) const;

	//@cmember
	/* Retrieves the index of the first non-whitespace character.  */
	int FirstNonWhiteChar(int nLine) const;

/////////////////////////////////////////////
//@access Line ItemData
	
	//@cmember
	/* Retrieves an indexed bit flag for a given line. */
	virtual BOOL GetItemDataFlag(int nLine, unsigned int nFlag) const;

	//@cmember
	/* Sets or clears an indexed  bit flag for a given line. */
	void SetItemDataFlag(int nLine, unsigned int nFlag, BOOL bAdd);

	//@cmember
	/* Toggles the state of a bit flag for a given line. */
	virtual void ToggleItemDataFlag(int nLine, unsigned int nFlag);
	
	//@cmember
	/* Clears all lines of a given bit flag. */
	virtual void DeleteAllItemDataFlag(unsigned int nFlag);
	
	//@cmember
	/* Retrieves the next line number that has a given bit flag set. */
	virtual int GetNextFlag(int nLine, unsigned int nFlag, BOOL bForward) const;
	
	//@cmember
	/* Counts the number of lines with a given flag set. */
	virtual int CountItemDataFlag(unsigned int nFlag) const;

	//@cmember
	/*  Retrieves user data associated with the given line. */
	virtual SEC_DWORD GetItemData(int nLine) const;

	//@cmember
	/*  Sets user data associated with the given line. */
	virtual SEC_DWORD SetItemData(int nLine, SEC_DWORD dwItemData);

	//@cmember
	/* Retrieves the item data structure associated with a line. */
	virtual SECEditItemData* GetItemDataPtr(int nLine);

	//@cmember
	/* Deletes the item data associated with a line. */
	virtual void DeleteItemDataPtr(int nLine);

	//@cmember
	/* Helper function to manage the item data array. */
	virtual void InsertItemDataLines(int nNewLine, int nNumLines, BOOL bMoveDown);
	
	//@cmember
	/* Deletes the item data objects from the specified lines. */
	virtual void RemoveItemDataLines(int nStartLine, int nEndLine);

	//@cmember
	/* Called when any line data is deleted */
	virtual void OnDeleteLineData(SECEditItemData* pData, int nLine);

///////////////////////////////////////////////////////////////////////
//@access Objective Edit 1.x compatibility methods
public:

	//@cmember
	/* Initializes the SECEdit model object. */
	void ClearEdit();
	
	//@cmember
	/* Initializes the SECEdit model object. */
	void InitEdit();
	
	//@cmember
	/* Tests the model for the modified state.  */
	BOOL GetModified() const;

	//@cmember
	/* Saves the current text to a file.  */
	BOOL WriteFile(LPCTSTR lpszFileName);

	//@cmember
	/* Sets the keyword coloring key. */
	void SetFileMappingKey(LPCTSTR lpszKey = NULL);

	//@cmember
	/* Handle notifications of change for this SECEdit */
	virtual void OnUpdate(sfl::ISubject* pSubject, sfl::IMessage* pMsg);
	
//////////////////////////////////////////////////////////////
//@access Protected Data Members
protected:

	//@cmember
	/* Flag indicating if Syntax Coloring is enabled for this model */
	BOOL m_bSyntaxColoringEnabled;

	//@cmember
	/* Points to the buffer containing the text. */
	ISECEditBuffer* m_pEditBuffer;
	
	//@cmember
	/* Maintains multiline comment starting and ending positions. */
	SECEditMLCommentArray m_MLCommentArray;

	//@cmember
	/* RArray of syntax coloring information for each line */
	CTypedPtrArray<CPtrArray, SECEditLineColor*> m_LineColorArray;
	
	//@cmember
	/* Array of SECEditItemData objects associated with each line. */
	CTypedPtrArray<CPtrArray, SECEditItemData*> m_ItemDataArray;
	
	//@cmember
	/* Map of SECEditItemData objects associated with each line. */
	CTypedPtrMap<CMapPtrToPtr, SECEditItemData*, void*> m_ItemDataMap;

	//@cmember
	/* Stores the modified state of this text */
	BOOL m_bModified;

	//@cmember
	/* Flag indicating if this text is read only */
	BOOL m_bReadOnly;

	//@cmember
	/* Flag indicating of overstrike mode is enabled */
	BOOL m_bOverStrike;

	//@cmember
	/* Flag indicating if command grouping is enabled */
	BOOL m_bGroupCommands;

	//@cmember
	/* MAximum amount of characters permitted on a line */
	int m_nMaxWidth;

	//@cmember
	/* Tracks the lines that have been scanned for multiline keyword types */
	int m_nInvalidIndex;

	//@cmember
	/* Pointer to the current group command */
	SECEditCompositeCommand* m_pGroupCommand;

	//@cmember
	/* Pointer the the command on the undo stack when this text was saved */
	sfl::MvcCommand* m_pSaveCommand;

	//@cmember
	/* Pointer to the font information for this text */
	SECEditFontInfo* m_pFontInfo;
	
	//@cmember
	/* Pointer to the language this model observes */
	ISECEditLangConfig* m_pLanguage;

	//@cmember  CWang002:
	//An Indicator for Insert and Delete
	//In case Insert, true if the entire start line will be moved down
	//In case Delete, true if the start line will be completely replaced
	BOOL m_bInsertDeleteDownUp;


};

/////////////////////////////
// AutoDuck tag block block for SECEditCommandGroupHelper

//@doc SECEditCommandGroupHelper
//@mfunc | SECEditCommandGroupHelper | SECEditCommandGroupHelper |
// Constructs an SECEditCommandGroupHelper object.
//@comm The act of calling this constructor affects the state of
// the model.  The state of the model is restored when this object
// is destroyed (goes out of scope).
//@parm SECEdit* | pEdit | Points to an SECEdit data model object.
//@xref <c SECEditCommandGroupHelper>

// adinsert AutoDuck insertion point for SECEditCommandGroupHelper
//@doc SECEditCommandGroupHelper
//@class This class provides a means by which a set of commands
// can be easily grouped together programmatically.  After instantiating
// an object of this type on the stack, all commands that are executed
// while the command group helper object is in scope will be grouped
// together by the <c SECEdit> model object.  When this object goes out 
// of scope, it state of the SECEdit model object is restored, and 
// commands are no longer grouped.
//@devnote The macro SECEDIT_SET_UNDO_GROUP can be used to create an undo
// group. Usage:
//
// SECEDIT_SET_UNDO_GROUP(x)
//
// where "x" is a pointer to the SECEdit object for which to group
// the operations. All commands logged in the same scope after
// this macro is defined will be grouped.
class SECEditCommandGroupHelper
{
public:
	//@cmember
	/* Constructor */
	SECEditCommandGroupHelper(SECEdit* pEdit)
	{
		ASSERT(pEdit);
		m_pEdit = pEdit;
		m_bUndoGroup = m_pEdit->GetUndoGroup();
		if(!m_bUndoGroup)
		{
			m_pEdit->SetUndoGroup(TRUE);
		}
	}

	~SECEditCommandGroupHelper()
	{
		ASSERT(m_pEdit);
		if(!m_bUndoGroup)
		{
			m_pEdit->SetUndoGroup(FALSE);
		}
	}

private:
	SECEdit* m_pEdit;
	BOOL m_bUndoGroup;

};

#define SECEDIT_SET_UNDO_GROUP(x) SECEditCommandGroupHelper _SECEditCommandGroupHelper(x);


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDIT_H__
