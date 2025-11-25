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
// Author: Stefan Hoenig
//

// gxautscr.h : header file
//

#ifndef _GXAUTSCR_H_
#define _GXAUTSCR_H_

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
// CGXAutoScrollPlugin window

class CGXAutoScrollPlugin : public CGXPluginComponent
{
// Construction
public:
	CGXAutoScrollPlugin(CGXGridCore* pGrid);

// Attributes
public:
	CGXGridCore* m_pGrid;
	BOOL m_bScrollVert;
	BOOL m_bScrollHorz; 
	SEC_UINT m_nTimer;
	CRect m_rectScroll;
	DWORD m_dwCurrentTick;
	DWORD m_dwLastTick;
	int m_nNextScrollTicks;
	int m_nNextMouseMoveTicks;
	CPoint m_ptOrgPos;
	int m_nScrollBy;
	int m_nLastDistance;
	int m_nScrollDirection;
	UINT m_nSpeedKeyChar;
	UINT m_nSpeedKeyFlags;


// Operations
public:
	void KillAutoScroll();

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CGXAutoScrollPlugin)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CGXAutoScrollPlugin();

	// Generated message map functions
protected:
	//{{AFX_MSG(CGXAutoScrollPlugin)
	afx_msg void OnTimer(SEC_UINT nIDEvent);
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnRButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnCancelMode();
	afx_msg void OnKeyDown(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKeyUp(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnKillFocus(CWnd* pNewWnd);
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

//

#endif //_GXAUTSCR_H_
