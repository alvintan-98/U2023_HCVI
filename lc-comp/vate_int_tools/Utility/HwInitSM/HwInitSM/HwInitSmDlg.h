// HwInitSmDlg.h : header file
//

#pragma once
#include "afxwin.h"


// CHwInitSmDlg dialog
class CHwInitSmDlg : public CDialog
{
// Construction
public:
	CHwInitSmDlg(CWnd* pParent = NULL);	// standard constructor

// Dialog Data
	enum { IDD = IDD_HWINITSM_DIALOG };

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);	// DDX/DDV support


// Implementation
protected:
	HICON m_hIcon;

	// Generated message map functions
	virtual BOOL OnInitDialog();
	afx_msg void OnPaint();
	afx_msg HCURSOR OnQueryDragIcon();
	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnRefresh();
	CListBox m_LIST1;
};
