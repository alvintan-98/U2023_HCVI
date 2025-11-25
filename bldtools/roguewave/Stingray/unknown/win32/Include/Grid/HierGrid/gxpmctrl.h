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
// gxpmctrl.h

// This file contains declaration for the CGXPMControl

#ifndef GX_PMCONTROL
#define GX_PMCONTROL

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

class CGXPMControl : public CGXControl
{
	DECLARE_CONTROL(CGXPMControl)
public:
	// Constructor and destructor
	CGXPMControl(CGXGridCore* pGrid);
	virtual ~CGXPMControl();

	enum Alignment{top, bottom, left, right, center};

	BOOL CreateControl(int nID);

	// Class members
	int m_nAlignment;
	int m_nState;
	int m_nLogicalCenter;	// Used while drawing the expanded state; Specifies the height
							// of the top portion  of the cell within which the PMBox will be centered.

	// CGXControl overrides
	// Operations
	virtual void DrawPMBox(CDC* pDC, CRect& outRect, const CGXStyle& style);
	virtual void Draw(CDC* pDC, CRect rect, ROWCOL nRow, ROWCOL nCol, const CGXStyle& style, const CGXStyle* pStandardStyle);
	virtual void Init(ROWCOL nRow, ROWCOL nCol);
	virtual void SetValue(LPCTSTR pszRawValue);
	virtual BOOL GetValue(CString& strResult);
	// virtual BOOL GetControlText(CString& strResult, ROWCOL nRow, ROWCOL nCol, LPCTSTR pszRawValue, const CGXStyle& style);
};

//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif //GX_PMCONTROL
