#pragma once


// CHDList dialog

class CHDList : public CDialog, public production_manager_interface
{
	DECLARE_DYNAMIC(CHDList)

public:
	CHDList(CWnd* pParent = NULL);   // standard constructor
	virtual ~CHDList();

// Dialog Data
	enum { IDD = IDD_HDLIST_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CListBox m_hdlist;
	CString select_handler;
	afx_msg void OnBnClickedOk();
	afx_msg void OnBnClickedCancel();
	BOOL OnInitDialog();
	
	afx_msg void OnLbnSelchangeListHandler();
	afx_msg void OnBnClickedBtnRefresh();
	afx_msg void OnBnClickedBtnGet();
	afx_msg void OnBnClickedBtnFilter();
	CString m_handler;
};
