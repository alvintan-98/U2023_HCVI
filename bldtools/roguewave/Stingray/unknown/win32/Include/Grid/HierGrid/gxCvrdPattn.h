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
// gxCvrdPattn.h
#ifndef _GX_COVERED_PATTERN
#define _GX_COVERED_PATTERN

//
// GridMFC Extension DLL
// initialize declaration context
//

#ifdef _GXDLL
	#undef AFXAPP_DATA
	#define AFXAPP_DATA AFXAPI_DATA
	#undef AFX_DATA
	#define AFX_DATA    GX_DATAEXT
#endif

class CGXCoveredCellPatternMap
{
public:
	int GetColCount() const;
	virtual int GetRowHeaderWidth() const;
	void SetRowHeaderWidth(int nHdrWidth);
	int GetColWidth(int nPatternCol);
	void CalcColCount();
	void SetColWidth(int nPatternCol, int nColWidth);
	BOOL GetAbsRangeFromPatternCell(ROWCOL nLogRow, ROWCOL nLogCol, ROWCOL& nAbsTopRow, ROWCOL& nAbsLeftCol, CGXRange* range = NULL);
	CGXRange* GetSpanCellsRowCol(ROWCOL nRow, ROWCOL nCol, CGXRange& range, ROWCOL* nPatternCol);
	ROWCOL GetRowSpan();
	CGXCoveredCellPatternMap();
	void SetColCount(ROWCOL nCols);
	void InsertCols(ROWCOL nCol, ROWCOL nCount);
	void RemoveCols(ROWCOL nCol, ROWCOL nCount);
	void SetColWidths(CDWordArray* pArrayWidths);	// The width should be specified in Colwidth units where each unit is 5 pixels...
	void MoveColWidth(int nFromCol, int nToCol, int nDestCol);
	void SetRowBreaks(CDWordArray* pArrayBreaks, CWordArray* panIndentWidths = NULL);
	const CDWordArray* GetRowBreaks() const;
	ROWCOL GetEffectiveColCount() const;
	BOOL PurgeEmptyRows();
	BOOL GetRowOfCol(int nCol, int& nRow);

	virtual CGXCoveredCellPatternMap& operator=(const CGXCoveredCellPatternMap& map);

	CDWordArray m_colWidths;	// The width of each column...
	CWordArray m_indentWidths;	// The width of each indent in each row.
	WORD	m_wChildIndentWidth;// Indent width for each child.
	
	BOOL m_bIsHeaders;			// Turn on/off headers.
	ROWCOL m_nDefaultCellWidth;	// In multiples of core grid cells.
	UINT m_nCellWidthPrecision;			// Default Width of each core grid cell, in logical points
	unsigned short m_nPMButtonCellWidth;	// Plus Minus Button Cell Width. In multiples of cell-width precision.

protected:

	ROWCOL m_nCols;				// The no. of columns...
	CDWordArray m_rowBreaks;	// Breaks as to where the row wraps...
	ROWCOL m_nBreaks;				// This is equal to no. of rows a record spans as it wraps...
	ROWCOL m_nEffectiveColCount;
	DWORD m_nRowHeaderWidth;			// Row header width in multiples of cell-width precision.
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

//
#endif //_GX_COVERED_PATTERN
