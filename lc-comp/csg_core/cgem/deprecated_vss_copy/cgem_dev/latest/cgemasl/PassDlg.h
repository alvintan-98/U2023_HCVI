#if !defined(AFX_PASSDLG_H__1CF97F0A_0DC3_4D47_B05F_DA17FDE439A7__INCLUDED_)
#define AFX_PASSDLG_H__1CF97F0A_0DC3_4D47_B05F_DA17FDE439A7__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// PassDlg.h : header file
//

/////////////////////////////////////////////////////////////////////////////
// PassDlg dialog

class PassDlg : public CDialog
{
// Construction
public:
	PassDlg(CWnd* pParent = NULL);   // standard constructor

// Dialog Data
	//{{AFX_DATA(PassDlg)
	enum { IDD = IDD_PASSWORD_DLG };
	CString	m_pwd;
	//}}AFX_DATA


// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(PassDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
    bool m_bInvalidPassword;

	// Generated message map functions
	//{{AFX_MSG(PassDlg)
	virtual void OnOK();
	afx_msg void OnChangeEditPwd();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_PASSDLG_H__1CF97F0A_0DC3_4D47_B05F_DA17FDE439A7__INCLUDED_)
