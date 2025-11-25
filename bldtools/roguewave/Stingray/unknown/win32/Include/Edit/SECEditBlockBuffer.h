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

#ifndef __SECEDITBLOCKBUFFER_H__
#define __SECEDITBLOCKBUFFER_H__

// Objective Edit Extension DLL
// Initialize declaration context
#ifdef _SECEDITDLL
	#undef AFX_DATA
	#define AFX_DATA SECEDIT_DATAEXT
#endif // _SECEDITDLL


// SECEditBlockBuffer.h: interface for the SECEditBlockBuffer class.
//
//////////////////////////////////////////////////////////////////////

#include "SECEditAll.h"



class SECEditBufferArray : public CArray<TCHAR, TCHAR>
{
public:
	SECEditBufferArray()
	{
		m_nVirtualOffsetStart = 0;
	}

	virtual ~SECEditBufferArray(){};
	
	int m_nVirtualOffsetStart;

	int GetVirtualOffsetStart()
	{
		return m_nVirtualOffsetStart;
	}

	int GetVirtualOffsetEnd()
	{
		return GetTextSize() + GetVirtualOffsetStart();
	}

	int GetTextSize()
	{
		
		ASSERT(GetSize() < 0x100000000);
		
		int nTextSize = static_cast<int>(GetSize()) - 1;
		ASSERT(nTextSize >= 0);
		return nTextSize;
	}
};

/////////////////////////////
// AutoDuck tag block block for SECEditBlockBuffer 

//@doc SECEditBlockBuffer
//@mdata CArray  | SECEditBlockBuffer | m_LineStartArray | Array of the virtual text offsets for the start of each line.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata int  | SECEditBlockBuffer | m_nTopInvalidLine | Line index of the topmost known buffer line not yet validated.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata int  | SECEditBlockBuffer | m_nTopInvalidBuffer | Array buffer index of the most topmost known buffer not yet validated.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata int  | SECEditBlockBuffer | m_nMaxBufferSize | The maximum size in bytes of each element in the buffer array.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata TCHAR  | SECEditBlockBuffer | m_chLineEnd | Character used to delineate the line ends in the text buffer.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata TCHAR  | SECEditBlockBuffer | m_chLineBreak | The line break character for the text buffer.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata int  | SECEditBlockBuffer | m_nLineCount | The current line count.
//@xref <c SECEditBlockBuffer>

//@doc SECEditBlockBuffer
//@mdata int  | SECEditBlockBuffer | m_nMaxLineLength |
// The maximum length in visible TCHARs a line can attain. The
// default value is set in the constructor to be 50.
//@xref <c SECEditBlockBuffer>

// adinsert AutoDuck insertion point for SECEditBlockBuffer 
//@doc SECEditBlockBuffer 
//@class The SECEditBlockBuffer class implements the <c ISECEditBuffer> interface,
// through which the <c SECEdit> model interacts with the actual text data.  This
// allows greater flexibility for providing different implementations for managing
// the actual text data without having to make changes to the model itself.
//<nl>The current implementation is that the entire text buffer is maintained in a 
// single blcok.  Soon this implementation will change such that it will utilize
// an array of SECEditBufferArray objects, each containing a portion of the text data.
//@base public | ISECEditBuffer
//@base public | CTypedPtrArray\<CObArray, SECEditBufferArray*\>
//@xref <c ISECEditBuffer> <c SECEdit> <c SECEditBufferArray>
class SECEditBlockBuffer : public ISECEditBuffer , 
						   public CTypedPtrArray<CObArray, SECEditBufferArray*>
{
public:

//@access Creation / initialization

	//@cmember
	/* Constructor. */
	SECEditBlockBuffer();
	
	virtual ~SECEditBlockBuffer();

//@access Array methods
	
	//@cmember
	/* Retrieves the specified element. */
	virtual SECEditBufferArray*& ElementAt(int nIndex);
	
	//@cmember
	/* Retrieves the element at the given index. */
	virtual SECEditBufferArray*& operator[](int nIndex);
	
	//@cmember
	/* Retrieves the element at the given index.  */
	virtual SECEditBufferArray* operator[](int nIndex) const;
	
	//@cmember
	/* Retrieves the element at the given index. */
	virtual SECEditBufferArray* GetAt(int nIndex) const;
	
//@access ISECEditBuffer implemtation
	
	//@cmember
	/* Insert Text into the buffer */
	virtual BOOL Insert(SECEditLineColPair& lcpInsertBlock, LPCTSTR lpszText, int nLength = -1);

	//@cmember
	/* Delete the text within the specified block. */
	virtual BOOL ClearTextBlock(const SECEditLineColPair& lcpDeleteBlock);
	
	//@cmember
	/* Gets the count of lines in this text buffer. */
	virtual int GetLineCount();
	
	//@cmember
	/* Gets the length of the given line, including line end characters. */
	virtual int GetLineLength(int nLine);
	
	//@cmember
	/* Gets the visible length of this line. */
	virtual int GetLineVisibleLength(int nLine);
	
	//@cmember
	/* Sets the line end character. */
	virtual void SetLineEnd(TCHAR chLineEnd);
	
	//@cmember
	/* Gets the line end character. */
	virtual TCHAR GetLineEnd();
	
	//@cmember
	/* Gets the line break character. */
	virtual TCHAR GetLineBreakChar();
	
	//@cmember
	/* Sets the line break character.  */
	virtual void SetLineBreakChar(TCHAR chLineBreak);
	
	//@cmember
	/* Retrieves a block of text from the text buffer. */
	virtual int GetTextBlock(LPCTSTR& lpszBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1);
	
	//@cmember
	/* Retrieves a block of text from the text buffer. */
	virtual BOOL GetTextBlock(CString& strBlock, int nStartLine, int nStartCol = 0, int nEndLine = -1, int nEndCol = -1);
	
	//@cmember
	/* Initializes the text buffer. */
	virtual BOOL Init();
	
	//@cmember
	/* Finds the given text in the text buffer. */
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
						 int nStopCol = -1);

	//@cmember
	/* Converts a line and column position into an index. */
	virtual int LineIndex(int nLine, int nCol = 0);
	
	//@cmember
	/* Converts an index position into line and column. */
	virtual BOOL LineColFromChar(int nIndex, int& nLine, int& nCol);

	//@cmember
	/* Writes the buffer to a file. */
	virtual void Write(CFile* pFile, BOOL bSaveAsUnicodeText = FALSE);

	// Diagnostic
#ifdef _DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
	LPCTSTR GetBufferData() const;
#endif

//@access Implementation
protected:
	
	//@cmember
	/* Counts the number of line ends in the current buffer. */
	int CountLineEndsInBuffer(LPCTSTR lpszText, int nLength, int* pLastLineLength = NULL);
	
	//@cmember
	/* Returns the buffer index for a given offset. */
	virtual int GetBufferNo(int nOffset, BOOL bKeepBeforeLineEnd = FALSE);
	
	//@cmember
	/* Retrieves the line data for the line at the given virtual offset. */
	LPTSTR GetData(int nOffset);
	
	//@cmember
	/* Retrieves virtual offset of the last line in the buffer. */
	int GetLastLine();
	
	//@cmember
	/* Returns the column index for a given offset. */
	int GetLineCol(int nOffset, int* pCol = NULL);
	
	//@cmember
	/* Checks the validity of the given line and column indices.*/
	int IsLineColValid(int nLine, int nCol);
	
	//@cmember
	/* Signals the virtual offsets for element(s) in the buffer array have changed. */
	virtual void NotifyBufferArrayChanged(int nBuffer);
	
	//@cmember
	/* Checks the text at the given offset and length for a whole word.*/
	virtual BOOL WholeWord(int nOffset, int nLength);
	
	//@cmember
	/* Helper method for writing a segment of the buffer to a file. */
	virtual void WriteToFile(CFile* pFile, int nOffset, int nBytes, BOOL bSaveAsUnicodeText);
	
	// Internal Implementation
	// The text is stored in an array of pointers to TCHAR arrays
	// this way, very large files may still be edited very quickly

	// Line start helper array
	struct _LineInfo
	{
		int linestart;
		int vislen;

		_LineInfo()
		{
			linestart = 0;
			vislen = -1;
		}

		_LineInfo(int nLineStart, int nVisLen = -1)
		{
			linestart = nLineStart;
			vislen = nVisLen;
		}
	};

	//@cmember
	/* Array of the virtual offsets for the start of each line. */
	CArray<_LineInfo, _LineInfo> m_LineStartArray;
	
	//@cmember
	/* Line number of the topmost known buffer line not yet validated.  */
	int m_nTopInvalidLine;

	// Buffer Array helper
	//@cmember
	/* Array buffer index of the most topmost known buffer not yet validated. */
	int m_nTopInvalidBuffer;
	
	//@cmember
	/* The maximum size in bytes of each element in the buffer array. */
	int m_nMaxBufferSize;

	// Line Count helpers
	//@cmember
	/* The current line count. */
	int m_nLineCount;

	//@cmember
	/* Character used to delineate the line ends in the text buffer. */
	TCHAR m_chLineEnd;
	
	//@cmember
	/* The line break character for the text buffer. */
	TCHAR m_chLineBreak;

	//@cmember
	/* The maximum length a line can attain. */
	int m_nMaxLineLength;

	// Split the buffer at nLine/nCol and adjust lcpBlock to account for this
	void SplitBuffer(int nLine, int nCol, SECEditLineColPair& lcpBlock);

	// Make a line end string
	CString GetLineEndString() const;

	virtual BOOL DoInsert(SECEditLineColPair& lcpInsertBlock, LPCTSTR lpszText, int nLength = -1);
};


/////////////////////////////////////////////////////////////////////////////
// Objective Edit Extension DLL
// Reset declaration context
#undef AFX_DATA
#define AFX_DATA

#endif //__SECEDITBLOCKBUFFER_H__
