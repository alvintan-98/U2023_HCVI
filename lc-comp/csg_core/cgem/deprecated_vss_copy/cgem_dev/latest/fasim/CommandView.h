// CommandView.h : interface of the CCommandView class
//
/////////////////////////////////////////////////////////////////////////////

#if !defined(AFX_CommandView_H__743403E8_CC1F_46D8_84E4_EB5AE1B96C62__INCLUDED_)
#define AFX_CommandView_H__743403E8_CC1F_46D8_84E4_EB5AE1B96C62__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "SessionLogDlg.h"
#include "LogBuf.h"

/////////////////////////////////////////////////////////////////////////////
// CCommandView window

class CCommandView : public CFormView
{
protected:
	CSessionLogDlg	m_LogDlg;
protected:
	CCommandView();           // protected constructor used by dynamic creation
	DECLARE_DYNCREATE(CCommandView)

// Form Data
public:
	//{{AFX_DATA(CCommandView)
	enum { IDD = IDD_COMMANDS };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

// Attributes
public:

// Operations
public:
	void	SetLog(CLogBuf* pLog);

void CCommandView::AddLog(CLogBuf* pLog, POSITION pos, COLORREF crColour);
    

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCommandView)
	public:
	virtual BOOL Create(LPCTSTR lpszClassName, LPCTSTR lpszWindowName, DWORD dwStyle, const RECT& rect, CWnd* pParentWnd, UINT nID, CCreateContext* pContext = NULL);
	virtual BOOL DestroyWindow();
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	virtual ~CCommandView();
#ifdef DEBUG
	virtual void AssertValid() const;
	virtual void Dump(CDumpContext& dc) const;
#endif

	void	ArrangeControls();
	// Generated message map functions
	//{{AFX_MSG(CCommandView)
	afx_msg void OnSize(UINT nType, int cx, int cy);
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CommandView_H__743403E8_CC1F_46D8_84E4_EB5AE1B96C62__INCLUDED_)
