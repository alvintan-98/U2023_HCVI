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

#ifndef __ISECEDITBUFFER_H__
#define __ISECEDITBUFFER_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL

// Forward declaration for CFile
class CFile;


//@doc ISECEditBuffer
//@mfunc BOOL | ISECEditBuffer| Insert | Inserts text into the buffer.
//@rdesc Returns non-zero if the insert succeeded; otherwise 0.
//@parm int | nLine | The line index on which to insert the new text.
//@parm int | nCol | The column index on the line to insert the new text.
//@parm LPCTSTR | lpszText | Points to the text to be inserted into the buffer.
//@parmopt int | nLength | -1 | The number of characters to insert, or -1 to insert
// the text up to a terminating NULL.
//@parmopt int* | pEndLine | NULL | Output parameter.  Points to the line index on 
// which the newly inserted text stops.
//@parmopt int* | pEndCol | NULL | Output parameter.  Points to the column index just 
// following the newly inserted text.
//@comm Insert nLength TCHARs of lpszText at the given line and column index positions. 
// If nLength is -1, inserts up to the terminating NULL.  The line and column positions 
// are zero based indices.
//@xref<c ISECEditBuffer> <mf ISECEditBuffer::ClearTextBlock> <mf ISECEditBuffer::GetTextBlock>

//@doc ISECEditBuffer
//@mfunc BOOL | ISECEditBuffer| ClearTextBlock | Deletes the text between the line/column index
// positions given.
//@rdesc Returns non-zeor if succeeded; otherwise 0.
//@parm int | nStartLine | The starting line index for the delete.
//@parm int | nStartCol  | The starting column index for the delete
//@parm int | nEndLine   | The ending line index for the delete.
//@parm int | nEndCol    | The ending column index for the delete.
//@comm the line and column positions are zero based indices.
//@xref<c ISECEditBuffer> <mf ISECEditBuffer::Insert> <mf ISECEditBuffer::GetTextBlock>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer| GetLineCount | Gets the count of lines in this text buffer.
//@rdesc Returns the number of lines in the text buffer.  If the buffer is empty, 
// the line count will return as 1, representing the single empty line.
//@xref <c ISECEditBuffer>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer| GetLineVisibleLength | Get the number of displayable characters
// on the given line, up to but not including any line end characters.
//@rdesc The length of the line not including line end characters.  If the line index is 
// invalid, returns -1.
//@parm int | nLine | The zero-based line index for which to return the length.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::GetLineLength>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer| GetLineLength | Gets the number of characters on the given line, 
// including line end characters.
//@rdesc The length of the line including line end characters.  If the line index is
// invalid, returns -1.
//@parm int | nLine | The line for which to return the length.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::GetLineVisibleLength>

//@doc ISECEditBuffer
//@mfunc void | ISECEditBuffer | SetLineEnd | Sets the character that will be used to determine
// the line ends in the text buffer
//@rdesc void
//@parm TCHAR | chLineEnd | The line end character.
//@devnote The character returned by GetLineEnd will be used to determine the line ends for lines of text
// in this text buffer. The visible length of this line will be calculated by finding the
// characters up to the character returned by GetLineBreakChar or GetLineEnd. For example,
// in Developer Studio<cp>, a line can be terminated with the \r\n combination or by \n.
// To emulate this behavior in Objective Edit, the line break character should be set to
// \r and the line end character should be set to \n. (This is the default setting)
//
// This could be used in the situation where you wanted to "hide" some data at the end of line,
// for example: This is a line\rHidden text\n<nl>
// Objective Edit would report the length of this line as 27, and the visible portion of the line
// as 14. Only the first 14 characters of this line would be rendered.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::GetLineEnd>
// <mf ISECEditBuffer::GetLineBreakChar> <mf ISECEditBuffer::SetLineBreakChar>

//@doc ISECEditBuffer
//@mfunc void | ISECEditBuffer | GetLineEnd | Returns the character that will be used to determine
// the line ends in the text buffer
//@rdesc The character used to determine the line ends.
//@comm See the Developer Notes in <mf ISECEditBuffer::SetLineEnd> for more information regarding 
// line end characters.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::SetLineEnd>
// <mf ISECEditBuffer::GetLineBreakChar> <mf ISECEditBuffer::SetLineBreakChar>

//@doc ISECEditBuffer
//@mfunc void | ISECEditBuffer | SetLineBreakChar | Sets the line break character for the text buffer.
//@rdesc void
//@parm TCHAR | chLineBreak | The line break character.
//@comm See the Developer Notes in <mf ISECEditBuffer::SetLineEnd> for more information regarding line 
// end characters.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::SetLineEnd>
// <mf ISECEditBuffer::GetLineEnd> <mf ISECEditBuffer::GetLineBreakChar>

//@doc ISECEditBuffer
//@mfunc TCHAR | ISECEditBuffer | GetLineBreakChar | Gets the line break character for the text buffer
//@rdesc The line break character for the buffer
//@comm See the Developer Notes in <mf ISECEditBuffer::SetLineEnd> for more information regarding line ends.
//@xref <c ISECEditBuffer> <mf ISECEditBuffer::SetLineEnd>
// <mf ISECEditBuffer::GetLineEnd> <mf ISECEditBuffer::SetLineBreakChar>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer | GetTextBlock | Retrieves a pointer to or copies a block of text from
// the text buffer.
//@rdesc One of the overloaded methods returns the number of characters contained in the requested text, or -1 for failure.
// The other returns non-zero if successful; otherwise 0.
//@syntax virtual int GetTextBlock(LPCTSTR& lpszBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1)
//@syntax virtual BOOL GetTextBlock(CString& strBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1)
//@parm LPCTSTR& | lpszBlock | Output parameter.  Reference to the block of text to be set.
//@parm CString& | strBlock | Output parameter. Reference to a CString that the requested block 
// is copied into.
//@parm int | nStartLine | The starting line index for the requested block of text.
//@parm int | nStartCol | The starting column index on the starting line.
//@parm int | nEndLine | The ending line index for the requested block of text.
//@parm int | nEndCol | The ending column index on the ending line.
//@comm If nEndLine and nEndCol are -1, then the requested block is up to and including the line
// end characters of the line specified by nStartLine.
//@devnote <c SECEditViewport> , <c SECEditController>, and <c SECEdit> will always call the first override
// that sets the pointer to the block of text. If this returns -1, then Objective Edit will call the second 
// override that takes the CString reference parameter. The provided implementation of <c ISECEditBuffer>, 
// <c SECEditBlockBuffer> stores its text in an array of blocks of text, so it can always return the pointer 
// to the text unless the requested text spans a block boundary. These blocks are always bounded by a line end, 
// so a request for the pointer to text on a single line  will always succeed when using the default implementation.
// If you derive your own implementation of ISECEditBuffer, it is recommended that you return the
// pointer to the text if possible, even if on a line by line basis.
//@xref <c ISECEditBuffer> <c SECEditBlockBuffer>

//@doc ISECEditBuffer
//@mfunc BOOL | ISECEditBuffer | Init | Initializes the text buffer.
//@rdesc Returns non-zero if successful; otherwise 0.
//@comm Init must be called before calling any of the other methods of ISECEditBuffer, but may also
// be called to reinitialize the text buffer. Each derivation of ISECEditBuffer may implement
// this function differently but should expect this to be called before other use.
//@xref<c ISECEditBuffer>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer | LineIndex | Returns a virtual index into the buffer for the given 
// line and column in the text buffer.
//@parm int | nLine | The line index of the text.
//@parmopt int | nCol | 0 | The column index on the given line.
//@xref <c ISECEditBuffer>

//@doc ISECEditBuffer
//@mfunc BOOL | ISECEditBuffer | LineColFromChar | Returns the line and column into the buffer for 
// a given virtual index into the text buffer.
//@parm int | nIndex | The virtual index into the text buffer.
//@xref <c ISECEditBuffer>

//@doc ISECEditBuffer
//@mfunc int | ISECEditBuffer | FindText | Finds a search string in the text buffer.
//@rdesc Returns the length of match if successful; otherwise 0.
//@parm int | nLine | The line index to begin the search.
//@parm int | nCol | The column index on the line to start search
//@parm int& | nResultLine | Output parameter.  The line index where a match was located.
//@parm int& | nResultCol |  Output parameter.  The column index where a match was located.
//@parm LPCTSTR | lpszText | Points to the text to search for.
//@parm BOOL | bDown | Indicates direction to search.
//@parm BOOL | bWrapAround | Indicates whether to wrap around the
// text buffer if the search hits the boundary of the buffer.
//@parm BOOL | bMatchCase | Indicates whether to match case of searched text.
//@parm BOOL | bMatchWholeWord | Indicates whether to perform whole word search.
//@parm BOOL | bRegularExpression | Indicates whether to use regular expressions.
//@parmopt int | nStopLine | -1 | The line index to stop the search on.  If -1, specifies
// to continue to search until the end of document is reached.
//@parmopt int | nStopCol | -1 | The column index to stop the search on.  If -1, indicates
// to continue searching to the end of the line.
//@xref <c ISECEditBuffer>

//@doc ISECEditBuffer
//@mfunc void | ISECEditBuffer | Write | Saves the text buffer to a file.
//@parm CFile* | pFile | Points to a file object to save the buffer to.
//@parmopt BOOL | bSaveAsUnicodeText | FALSE | Indicates whether the text
// is being as Unicode or ASCII text.
//@xref <c ISECEditBuffer>

//@doc ISECEditBuffer
//@class ISECEditBuffer is an abstract base class that defines the interface for text
// storage and retrieval in Objective Edit
//@comm The <c SECEdit> object instantiates a an object derived from ISECEditBuffer, and all
// actions that translate into operations on the text buffer are through this interface. This 
// interface isolates text storage and retrieval operations, making the SECEdit model
// class less tightly coupled to the implementation for these operations, allowing for greater
// flexibility. Attributes such as breakpoints, keywords, etc., are handled by the SECEdit
// model object. <nl>
// For example, if you needed to provide a special mechanism for handling extremely large
// text files, you could derive from ISECEditBuffer and manage the loading and paging 
// of the file without interfering with the operations handled by the SECEdit model. To
// incorporate your derived class into the model, override SECEdit::GetNewEditBuffer and 
// create an instance of your derived class.  SECEdit will then interact with text buffer
// as usual through the ISECEditBuffer interface, which would now be implemented by the 
// new ISECEditBuffer-derived class.<nl>
// Many of the methods in this interface require line and column values.  These values are
// zero based indices.  The very first character entered into the buffer would be
// line index 0, column index 0.

class ISECEditBuffer
{
public:
	//@access Interface methods

	//@cmember
	/* Inserts text into the buffer. */
	virtual BOOL Insert(SECEditLineColPair& lcpInsertBlock, LPCTSTR lpszText, int nLength = -1) = 0;

	//@cmember
	/* Deletes the text between the line/col pair as specified */
	virtual BOOL ClearTextBlock(const SECEditLineColPair& lcpDeleteBlock) = 0;

	//@cmember
	/* Gets the count of lines in this text buffer. */
	virtual int GetLineCount() = 0;

	//@cmember
	/* Gets the length of this line, including line end characters. */
	virtual int GetLineLength(int nLine) = 0;

	//@cmember
	/* Gets the number of displayable characters on this line. */
	virtual int GetLineVisibleLength(int nLine) = 0;

	//@cmember
	/* Sets the line end character for this text buffer. */
	virtual void SetLineEnd(TCHAR chLineEnd) = 0;

	//@cmember
	/* Gets the line end character for this text buffer. */
	virtual TCHAR GetLineEnd() = 0;

	//@cmember
	/* Sets the line break character for this text buffer. */
	virtual void SetLineBreakChar(TCHAR chLineBreak) = 0;

	//@cmember
	/* Gets the line break character for this text buffer. */
	virtual TCHAR GetLineBreakChar() = 0;

	// Text retrieval
	// When retrieving text, it is always preferable to be able to just get a pointer to the
	// text, rather than constructing a CString copy
	// SECEditViewport will always try to get a pointer to the text 1st, and then get a CString
	// copy if the text storage cannot give a pointer to the text (as in a multiline selection
	// where the text is not stored ina contiguous buffer of memory)

	// Return a pointer to the requested text if possible, and return the amount of TCHARS needed
	// to get the text requested. Set lpszBlock to NULL and return -1 if unable to return the
	// text. nEndLine == -1 then return the text up to the end of the line

	//@cmember
	/* Retrieves a pointer to a block of text from the text buffer. */
	virtual int GetTextBlock(LPCTSTR& lpszBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1) = 0;

	//@cmember
	/* Retrieves a block of text between the specified positions. */
	virtual BOOL GetTextBlock(CString& strBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1) = 0;

	// Initialization. Each implementation of ISECEditBuffer may do a different things here
	// but this must be called prior to use

	//@cmember
	/* Initializes the text buffer. */
	virtual BOOL Init() = 0;

	//@cmember
	/* Returns a virtual index into the buffer for the given line and column indices. */
	virtual int LineIndex(int nLine, int nCol = 0) = 0;

	//@cmember
	/* Returns the line and column indices into the buffer for a given virtual index. */
	virtual BOOL LineColFromChar(int nIndex, int& nLine, int& nCol) = 0;

	virtual ~ISECEditBuffer(){};

	//@cmember
	/* Finds a search string in the text buffer. */
	virtual int FindText(int nLine,
						 int nCol,
						 int& nResultLine,
						 int& nResultCol,
						 LPCTSTR lpszText,
						 BOOL bDown,
						 BOOL bWrapAround,
						 BOOL bMatchCase,
						 BOOL bBatchWholeWord,
						 BOOL bRegularExpression,
						 int nStopLine = -1,
						 int nStopCol = -1) = 0;

	//@cmember
	/* Saves the text buffer to a file. */
	virtual void Write(CFile* pFile, BOOL bSaveAsUnicodeText = FALSE) = 0;
};

/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__ISECEDITBUFFER_H__
