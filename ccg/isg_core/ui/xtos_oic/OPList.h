#pragma once

// COPList dialog

class COPList : public CDialog
{
	DECLARE_DYNAMIC(COPList)

public:
	COPList(CWnd* pParent = NULL);   // standard constructor
	virtual ~COPList();

// Dialog Data
	enum { IDD = IDD_OPLIST_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();
	BOOL OnInitDialog();
	CListBox m_oplist;
	CString select_operator;
	afx_msg void OnBnClickedCancel();
	afx_msg void OnLbnSelchangeListOperator();
	afx_msg void OnBnClickedBtnAdd();
	CString m_operator;
	int WriteListFile(void);
	afx_msg void OnBnClickedBtnDelete();
};
