// FrameBar.h : header file
//  
/////////////////////////////////////////////////////////////////////////////

#if !defined(FrameBar_H_INCLUDED)
#define FrameBar_H_INCLUDED

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

////////////////////////////////////////////////////////////////////////////
// CFrameBar class

#include "CaptButton.h"

const UINT FBM_CLOSED = RegisterWindowMessage("Frame bar is closed");


class CFrameBar : public CControlBar
{
	DECLARE_DYNAMIC(CFrameBar)

public:
	enum CVisBtns
	{
		btNone,
		btClose,
		btBoth
	};
// Construction
public:
	CFrameBar();

// Attributes
protected:
	BOOL					m_bInRecalcNC;
	BOOL					m_bTracking;
	BOOL					m_bGripper;
	CVisBtns			m_Buttons;
	UINT					m_cxEdge;
	UINT					m_nDockBarID;
	CSize					m_sizeMin;
	CSize					m_sizeHorz;
	CSize					m_sizeVert;
	CSize					m_sizeFloat;
	CRect					m_rectBorder;
	CRect					m_rectTracker;
	CPoint				m_ptOld;
	CCaptButton		m_btnClose;
	CCaptButton		m_btnMinim;
	CImageList*		m_ImageList;
	CWnd*					m_pChild;
	CWnd*					m_pMsgWnd;

// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CFrameBar)
	public:
		virtual	void OnUpdateCmdUI(CFrameWnd* pTarget, BOOL bDisableIfNoHndler);
		virtual BOOL Create(CWnd* pParentWnd, UINT nFrameBarID,
                CWnd* pMsgWnd = NULL, LPCTSTR lpszWindowName = NULL,
                CVisBtns Btns = btClose,
                DWORD dwStyle = WS_CHILD | WS_VISIBLE | CBRS_TOP | CBRS_SIZE_DYNAMIC);
    virtual CSize CalcFixedLayout( BOOL bStretch, BOOL bHorz );
    virtual CSize CalcDynamicLayout( int nLength, DWORD dwMode );
		virtual BOOL IsFloating() const;
	//}}AFX_VIRTUAL

// Implementation
public:
	BOOL	IsHorzDocked() const;
	BOOL	IsVertDocked() const;

	void	DrawGripper(CDC* pDC);
	CRect	GetGripperRect();
	CRect	GetButtonRect();
	void	OnInvertTracker(const CRect& rect);
	void	StopTracking(BOOL bAccept);
	void	StartTracking();
	CPoint&	ClientToWnd(CPoint& point);
	virtual	~CFrameBar();
	void	AttachChild(CWnd* pChild, BOOL bAlignChild);
	void	Open(const CRect rc, BOOL bMaximized);
	void	Open();
	void	Close();
	void	GetFreeRect(LPRECT lpRect) const;
	void	MoveWindow(int x, int y, int nWidth, int nHeight, BOOL bRepaint = TRUE);
	void	MoveWindow( LPCRECT lpRect, BOOL bRepaint = TRUE);
	void	SetMinSize(CSize szMin) { m_sizeMin = szMin; }
public:

// Generated message map functions
protected:
	//{{AFX_MSG(CFrameBar)
	afx_msg void OnLButtonUp(UINT nFlags, CPoint point);
	afx_msg void OnMouseMove(UINT nFlags, CPoint point);
	afx_msg BOOL OnSetCursor(CWnd* pWnd, UINT nHitTest, UINT message);
	afx_msg void OnWindowPosChanged(WINDOWPOS FAR* lpwndpos);
	afx_msg void OnNcPaint();
	afx_msg void OnNcLButtonDown(UINT nHitTest, CPoint point);
	afx_msg UINT OnNcHitTest(CPoint point);
	afx_msg void OnNcCalcSize(BOOL bCalcValidRects, NCCALCSIZE_PARAMS FAR* lpncsp);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnCaptureChanged(CWnd *pWnd);
	afx_msg void OnLButtonDblClk(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg int	OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnButtonClose();
	afx_msg void OnUpdateButtonClose(CCmdUI* pCmdUI);
	afx_msg void OnButtonMinimize();
	afx_msg void OnUpdateButtonMinimize(CCmdUI* pCmdUI);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(FrameBar_H_INCLUDED)

