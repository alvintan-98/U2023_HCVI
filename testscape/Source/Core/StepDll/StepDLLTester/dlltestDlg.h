// dlltestDlg.h : header file
//

#if !defined(AFX_DLLTESTDLG_H__27365FC9_FC19_11D3_A935_0090271C6ABE__INCLUDED_)
#define AFX_DLLTESTDLG_H__27365FC9_FC19_11D3_A935_0090271C6ABE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CDlltestDlg dialog

class CDlltestDlg : public CDialog
{
// Construction
public:
	CDlltestDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CDlltestDlg)
	enum { IDD = IDD_DLLTEST_DIALOG };
	CListBox	m_c_list;
	CStatic	c_static_pic;
	CEdit	m_c_status;
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CDlltestDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CDlltestDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	afx_msg void OnLedTest();
	afx_msg void OnModuleId();
	virtual void OnOK();
	afx_msg void OnButton1();
	afx_msg void OnSbReset();
	afx_msg void OnSsPtrWrite();
	afx_msg void OnSsPtrRead();
	afx_msg void OnSsDataWrite();
	afx_msg void OnSsDataRead();
	afx_msg void OnSsCmdWrite();
	afx_msg void OnSsStatusRead();
	afx_msg void OnSsStart();
	afx_msg void OnSsAbort();
	afx_msg void OnStWrite();
	afx_msg void OnStSet();
	afx_msg void OnStReset();
	afx_msg void OnStRead();
	afx_msg void OnR0Read();
	afx_msg void OnR0Write();
	afx_msg void OnR1Read16();
	afx_msg void OnR1Write16();
	afx_msg void OnR1Write32();
	afx_msg void OnPhRegWrite();
	afx_msg void OnPhInpReadReg();
	afx_msg void OnPhInterReadReg();
	afx_msg void OnSetTimeout();
	afx_msg void OnGetBaddr();
	afx_msg void OnInitBaddr();
	afx_msg void OnboxRead();
	afx_msg void OnboxReadblock();
	afx_msg void OnboxWrite();
	afx_msg void OnflashReset();
	afx_msg void OnFlashPageRead();
	afx_msg void OnFlashPageWrite();
	afx_msg void OnflashIDRead();
	afx_msg void OnEEPromRead();
	afx_msg void OnEEPromWrite();
	afx_msg void OnStiWait();
	afx_msg void OnboxWriteblock();
	afx_msg void OnA();
	afx_msg void OnB();
	afx_msg void OnC();
	afx_msg void OnD();
	afx_msg void OnAll();
	afx_msg void OnTimer();
	afx_msg void OnLogView();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()

	void green();
	void gray();
	void red();
	void fail(char * str);

	HBITMAP b_gray, b_green, b_red;
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_DLLTESTDLG_H__27365FC9_FC19_11D3_A935_0090271C6ABE__INCLUDED_)
