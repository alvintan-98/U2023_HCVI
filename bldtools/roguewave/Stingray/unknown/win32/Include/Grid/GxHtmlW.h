// This is a part of the Objective Grid C++ Library.
// Copyright (C) 1999, 2002 Rogue Wave Software Inc.
// All rights reserved.
//
// This source code is only intended as a supplement to
// the Objective Grid Classes Reference and related
// electronic documentation provided with the library.
// See these sources for detailed information regarding
// the Objective Grid product.
//
//
// HtmlRW.h: interface for the CGXHtmlW class.
//
//////////////////////////////////////////////////////////////////////

#ifndef _GXHTMLRW_H_
#define _GXHTMLRW_H_

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif


#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#define gxHTML			_T("html")
#define gxHEAD			_T("head")
#define gxBODY			_T("body")
#define gxTITLE			_T("title")
#define gxMETA			_T("meta")
#define gxTABLE			_T("table")
#define gxTR			_T("tr")
#define gxTH			_T("th")
#define gxTD			_T("td")
#define gxFONT			_T("font")
#define gxFBOLD			_T("b")
#define gxFSTRIKE		_T("s")
#define gxFITALIC		_T("i")
#define gxFUNDERLINE	_T("u")
#define gxA				_T("a")

#define gxSPACE		_T("&nbsp;")

#define BEGIN_GX_TAG_MAP(xClass) \
	CGXTagHandlerEntry xClass::_gxTagHandlerEntries[] = {\

#define END_GX_TAG_MAP() \
	CGXTagHandlerEntry(NULL, _T("")), \
};

#define GX_TAG_MAP_ENTRY(strTag) \
	CGXTagHandlerEntry(new CGXTagDefaultHandler(strTag), strTag),

#define GX_TAG_MAP_ENTRY1(strTag, handler) \
	CGXTagHandlerEntry(new handler(strTag), strTag),


struct CellSpan
{
	int row;
	int col;
	CellSpan() 
	{
		row = col = 0;
	}
};

struct CGXTagInfo
{
	CString strAttrib;
	CString strContent;
	BOOL	bWrapByNewline;  // Need newline to wrap the content?
	BOOL	bEndingNewline; // Need newline at the end of the tag?
	CGXTagInfo(LPCTSTR lpszAttrib, LPCTSTR lpszContent, BOOL _bWrapByNewline = TRUE, BOOL _bEndingNewline = TRUE)
		: strAttrib(lpszAttrib), strContent(lpszContent)
	{
		bWrapByNewline = _bWrapByNewline;
		bEndingNewline = _bEndingNewline;
	}
};

class CGXTagHandler
{
protected:
	CString strTag;

public:
	CGXTagHandler(LPCTSTR lpszTag)
		: strTag(lpszTag)
	{
		strTag.TrimLeft();
		strTag.TrimRight();
	}
	virtual ~CGXTagHandler() {};

	virtual CString ComposeOutput(const CGXTagInfo& tagInfo) = 0;
};

class CGXTagDefaultHandler : public CGXTagHandler
{
public:
	CGXTagDefaultHandler(LPCTSTR lpszTag)
		: CGXTagHandler(lpszTag)
	{}
	virtual ~CGXTagDefaultHandler() {}
	virtual CString ComposeOutput(const CGXTagInfo& tagInfo);
};

struct CGXTagHandlerEntry
{
	CGXTagHandler* pHandler;
	CString strTag;

	CGXTagHandlerEntry(CGXTagHandler* _pHandler, LPCTSTR lpszTag)
		: pHandler(_pHandler), strTag(lpszTag)
	{
	}
	virtual ~CGXTagHandlerEntry()
	{
		if( pHandler != NULL )
			delete pHandler;
		pHandler = NULL;
	}
};


/////////////////////////////
// AutoDuck tag block block for CGXHtmlW  
// adinsert AutoDuck insertion point for CGXHtmlW  
//@topic CGXHtmlW   Class Overview |
//TODO Add your class overview here...

//@doc CGXHtmlW  
//@class This class adds HTML output support for Objective Grid. Application can choose to
//write a rectangular portion of the grid into HTML table. If no selection range is passed
//in, the write proceedure output the whole grid into a HTML table. If you passed in a
//selection range in the grid, then only the selected portion of the grid will be output
//to the HTML table. When output the grid into
//HTML table, application can change the output format by writing custom tag handler. By default,
//all the HTML table related tags is handled by the CGXTagDefaultHandler class. To use custom tag
//handler, you just need to add proper tag entry into the tag map table specifying the name of the
//tag handler class.

class CGXHtmlW  
{
protected:
	CString		 m_strFileName;  // Cache the file name

	CGXGridCore* m_pGrid;
	CGXRange*	 m_pSelectRange;

	static CGXTagHandlerEntry _gxTagHandlerEntries[];

public:
	//@cmember
	/* Get the pointer to the tag handler map */
	static CGXTagHandlerEntry* GetHandlerEntries() { return _gxTagHandlerEntries; }
	//@cmember
	/* Get the tag handler map size */
	static int	GetMapSize();

	//@cmember
	/* Composes the table cell attributes as a string */
	virtual CString GetCellAttribString(const CGXStyle& style, BOOL bCovered, const CellSpan& cellSpan);
	//@cmember
	/* Composes the table cell string */
	virtual CString GetTableCellString(int nRight, int nBottom, 
								 int nRow, int& nNextCol, 
								 CellSpan& cellSpan, BOOL bHeader = FALSE);
	//@cmember
	/* Composes the table cell font string */
	virtual CString GetFontAttribString(const CGXStyle& style);
	//@cmember
	/* Composes the table cell contents string */
	virtual CString GetCellContentString(int nRow, int nCol, const CGXStyle& style);
	//@cmember
	/* Composes the whole table attributes string */
	virtual CString GetTableAttrib();
	//@cmember
	/* Composes the whole table contents as a single string */
	virtual CString GetTableString();
	
	//@cmember
	/* Writes the portion of the grid as HTML into the given string */
	void WriteToString(CString& s);
	//@cmember
	/* Writes the portion of the grid as HTML into the given file */
	void WriteToFile(LPCTSTR lpszFileName);

	//@cmember
	/* Search the given tag from the tag handler map for its handler */
	CGXTagHandler* LookupTag(LPCTSTR lpszTag);

	//@cmember
	/* Create CGXHtmlW object */
	CGXHtmlW(CGXGridCore* pGrid, CGXRange* pSelectRange = NULL);
	virtual ~CGXHtmlW();


	//@cmember
	/* Get the grid view this object is working with */
	CGXGridCore* Grid() { return m_pGrid; }
};

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // _GXHTMLRW_H_
