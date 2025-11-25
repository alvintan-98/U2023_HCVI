#pragma once

#include "GPIBTest1.h"

#ifndef _SETDLG_H_
#define _SETDLG_H_
// CDialog_GPIB_Properties dialog

class CDialog_GPIB_Properties : public CDialog
{
public:
	CDialog_GPIB_Properties(CWnd* pParent = NULL);   // standard constructor
	virtual ~CDialog_GPIB_Properties();

// Dialog Data

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
	afx_msg void OnBnClickedButton_OK();
	afx_msg void OnBnClickedButtonCancel();
};
#endif