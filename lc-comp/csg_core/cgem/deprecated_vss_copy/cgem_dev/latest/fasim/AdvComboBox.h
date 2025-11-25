#if !defined(AFX_ADVCOMBOBOX_H__E1967E33_AE5F_11D3_A1ED_0040CA16E82E__INCLUDED_)
#define AFX_ADVCOMBOBOX_H__E1967E33_AE5F_11D3_A1ED_0040CA16E82E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// AdvComboBox.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// CAdvComboBox window

class CAdvComboBox : public CComboBox
{
private:
	BOOL	m_bEditable;
	CString	m_sTyped;

public:
	CAdvComboBox();

	BOOL	Create(const RECT& rect, CWnd* pParentWnd, UINT nID);

	BOOL	IsEditable() { return m_bEditable; }
	void	SetEditable(BOOL bEditable);
	void	Sort(BOOL bCaseSensitive);

public:

// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CAdvComboBox)
	//}}AFX_VIRTUAL

// Implementation
public:
	virtual ~CAdvComboBox();

	// Generated message map functions
protected:
	//{{AFX_MSG(CAdvComboBox)
	afx_msg void OnChar(UINT nChar, UINT nRepCnt, UINT nFlags);
	afx_msg void OnDropdown();
	afx_msg void OnCloseup();
	//}}AFX_MSG

	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_ADVCOMBOBOX_H__E1967E33_AE5F_11D3_A1ED_0040CA16E82E__INCLUDED_)
