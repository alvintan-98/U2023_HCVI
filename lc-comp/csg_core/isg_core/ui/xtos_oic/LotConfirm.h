#pragma once


// CLotConfirm dialog

class CLotConfirm : public CDialog
{
	DECLARE_DYNAMIC(CLotConfirm)

public:
	CLotConfirm(CWnd* pParent = NULL);   // standard constructor
	virtual ~CLotConfirm();

// Dialog Data
	enum { IDD = IDD_LOTCONFIRM_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedOk();	
	CString I_MODE;
	CString I_TESTER;
	CString I_STATION;
	CString I_PARA;
	CString I_HANDLER;
	CString I_DEVICE;
	CString I_SALECODE;
	CString I_PROGRAM;
	CString I_LOT;
	CString I_LOTSIZE;
	CString I_PARTNO;
	CString I_STEPID;
	CString I_DPKGQTY;
	afx_msg void OnBnClickedCancel();
};
