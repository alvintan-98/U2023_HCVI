#ifndef PassDlg_h_included
#define PassDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PassDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Admin password selection dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PassDlg : public CDialog
{
	DECLARE_DYNAMIC(PassDlg)
public:
	PassDlg(CWnd* pParent = NULL);
	virtual ~PassDlg();
	enum { IDD = IDD_PASS_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedOk();
    afx_msg void OnChangeEditPwd();

    CString m_pwd;
    bool m_bInvalidPassword;
};

#endif // #ifndef PassDlg_h_included
