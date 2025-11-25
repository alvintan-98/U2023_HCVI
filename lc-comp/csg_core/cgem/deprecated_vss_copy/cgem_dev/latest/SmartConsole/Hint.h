#if !defined(AFX_HINT_H__3BE36435_8B39_11D2_8976_00C0DFE6260C__INCLUDED_)
#define AFX_HINT_H__3BE36435_8B39_11D2_8976_00C0DFE6260C__INCLUDED_

#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
// Hint.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CHint window

class CHint : public CWnd
{
// Construction
public:
	CHint();

// Attributes
public:
	void SetPos(const CPoint pt);
// Operations
public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CHint)
	public:
	virtual BOOL Create(CWnd* pParentWnd);
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CHint();
	// Generated message map functions
protected:
	//{{AFX_MSG(CHint)
	afx_msg void OnPaint();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Developer Studio will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_HINT_H__3BE36435_8B39_11D2_8976_00C0DFE6260C__INCLUDED_)
