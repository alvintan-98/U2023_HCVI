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
// Author: Ricky Pearson
//
// gxctwnd.h : header file for the CGXCellTipWnd class
//

//RWP02a (entire file)

#ifndef _GXCTWND_H_
#define _GXCTWND_H_

#if _MFC_VER >= 0x0400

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


/////////////////////////////////////////////////////////////////////////////
// _gxCellTipWndHelper

class _gxCellTipWndHelper
{
public:
	static CString GetText(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static CSize GetTextSize(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static CPoint GetTextTopLeft(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static CPoint GetBitmapTopLeft(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static CRect GetAdjustedCellRect(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static CRect GetVisibleTextRect(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static UINT GetBitmapClipping(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static UINT GetTextClipping(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle);
	static UINT GetClippingOutsideCell(CGXControl* pControl, ROWCOL nRow, ROWCOL nCol, CGXStyle* pStyle, CRect* rcData);
};


/////////////////////////////////////////////////////////////////////////////
// CGXCellTipWnd

class CGXCellTipWnd : public CWnd
{
	DECLARE_DYNAMIC(CGXCellTipWnd)

// Construction
public:
	CGXCellTipWnd(){ASSERT(0);};
	CGXCellTipWnd(CGXGridCore* pGrid);

// Attributes
public:
	CGXGridCore*	m_pGrid;	// "Parent" grid

protected:
	DWORD			m_dwID;		// Cell tip ID for this class

	// Double buffering for background saves
	CBitmap			m_bmBackground;
	HBITMAP			m_hbmBackgroundOld;
	CDC				m_dcBackground;
	CRect			m_rcBackground;

// Operations
public:
	virtual BOOL CreateTipWnd();

// Implementation
public:
	virtual ~CGXCellTipWnd();
	virtual BOOL Show();
	virtual BOOL Hide();

	DWORD GetID()	{ return m_dwID; }

protected:
	void SaveBackground(CWnd* pWnd, const CRect& rect);
	void RestoreBackground(CWnd* pWnd);
	virtual void ForwardMouseMessage(UINT nFlags, CPoint point);
	virtual void ForwardMessage();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXCellTipWnd)
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnMButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnRButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
// CGXTextCellTipWnd

class CGXTextCellTipWnd : public CGXCellTipWnd
{
	DECLARE_DYNAMIC(CGXTextCellTipWnd)

// Construction
public:
	CGXTextCellTipWnd(CGXGridCore* pGrid);

// Attributes
public:

protected:
	CGXFont	m_font;				// Font for cell tip text
	CBrush	m_brBackground;		// Brush for cell tip background
	CRect	m_rcText;			// Rect for cell text

// Operations
public:
	virtual BOOL CreateTipWnd();
	void SetFont(CGXFont& font);
	void SetText(CString& strText);
	void SetTipRect(CRect& rcTip);
	void SetTextRect(CRect& rcText);

	CRect GetTextRect();

// Implementation
public:

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXCellTipWnd)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};


/////////////////////////////////////////////////////////////////////////////
// CGXStaticBitmapCellTipWnd

class CGXStaticBitmapCellTipWnd : public CGXCellTipWnd
{
	DECLARE_DYNAMIC(CGXStaticBitmapCellTipWnd)

// Construction
public:
	CGXStaticBitmapCellTipWnd(CGXGridCore* pGrid);

// Attributes
public:

protected:
	CBrush	m_brBackground;	// Brush for cell tip background
	HANDLE  m_hBitmap;		// Handle to cell's bitmap
	CRect	m_rcBitmap;		// Rect to draw bitmap in

// Operations
public:
	virtual BOOL CreateTipWnd();
	void SetBitmapHandle(HANDLE hBitmap);
	void SetTipRect(CRect rcTip);
	void SetBitmapRect(CRect& rcBitmap);

// Implementation
public:

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXStaticBitmapCellTipWnd)
	afx_msg void OnPaint();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////
//
// GridMFC extension DLL
// reset declaration context
//

#undef AFX_DATA
#define AFX_DATA
#undef AFXAPP_DATA
#define AFXAPP_DATA NEAR

#endif // _MFC_VER

#endif //_GXCTWND_H_
