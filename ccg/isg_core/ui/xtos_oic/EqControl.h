#pragma once

#include "SimaxTK.h"

// CEqControl dialog

class CEqControl : public CDialog
{
	DECLARE_DYNAMIC(CEqControl)

public:
	CEqControl(CWnd* pParent = NULL);   // standard constructor
	virtual ~CEqControl();

	CSimaxTK    MySimaxTK;
	int  SimaxModule;

	// Dialog Data
	enum { IDD = IDD_EQCONTROL_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	CString EQ_EQUIP;
	CString EQ_OPERATOR;
	afx_msg void OnBnClickedRadioEnable();
	CString EQ_CODE;
	CString EQ_VIEW_CODE;
	CString EQ_VIEW_MODE;
	int EQ_MODE_SELECTED;
	afx_msg void OnBnClickedRadioDisable();
	afx_msg void OnBnClickedRadioMaint();
	afx_msg void OnBnClickedRadioView();
	BOOL OnInitDialog();

	CString EQ_MESSAGE;
	afx_msg void OnBnClickedOk();
	CString EQ_COMMENT;
	int EqStatusChange(int cmode, char* cmd);
//	afx_msg void OnCbnSelchangeCboCode();
	CComboBox m_cbo_code;
//	afx_msg void OnCbnSetfocusCboCode();
	
//	afx_msg void OnCbnSelchangeCboCode();
};
