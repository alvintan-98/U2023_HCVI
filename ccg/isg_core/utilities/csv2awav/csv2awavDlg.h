// csv2awavDlg.h : header file
//

#if !defined(AFX_CSV2AWAVDLG_H__38BA3B8F_8E55_42A5_9BDB_62F74E336647__INCLUDED_)
#define AFX_CSV2AWAVDLG_H__38BA3B8F_8E55_42A5_9BDB_62F74E336647__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

/////////////////////////////////////////////////////////////////////////////
// CCsv2awavDlg dialog

class CCsv2awavDlg : public CDialog
{
// Construction
public:
	CCsv2awavDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	//{{AFX_DATA(CCsv2awavDlg)
	enum { IDD = IDD_CSV2AWAV_DIALOG };
		// NOTE: the ClassWizard will add data members here
	//}}AFX_DATA

	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CCsv2awavDlg)
	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support
	//}}AFX_VIRTUAL

// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	//{{AFX_MSG(CCsv2awavDlg)
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	//}}AFX_MSG
	DECLARE_MESSAGE_MAP()
};

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_CSV2AWAVDLG_H__38BA3B8F_8E55_42A5_9BDB_62F74E336647__INCLUDED_)
