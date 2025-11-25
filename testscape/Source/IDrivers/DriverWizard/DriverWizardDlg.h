// TestWizardDlg.h : header file
//

#if !defined(AFX_TESTWIZARDDLG_H__5F6AC1A7_05AD_11D4_9260_0050DA7B2038__INCLUDED_)
#define AFX_TESTWIZARDDLG_H__5F6AC1A7_05AD_11D4_9260_0050DA7B2038__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CDriverWizardDlg dialog

class CDriverWizardDlg : public CDialog
{
// Construction
public:
	CDriverWizardDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDriverWizardDlg)
	enum { IDD = IDD_TESTWIZARD_DIALOG };
	CString	m_testName;
	CString	m_prefix;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDriverWizardDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CDriverWizardDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
	afx_msg void OnDestroy();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	virtual void OnOK();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_TESTWIZARDDLG_H__5F6AC1A7_05AD_11D4_9260_0050DA7B2038__INCLUDED_)
