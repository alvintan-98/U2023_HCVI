#ifndef TextDlg_h_included
#define TextDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       TextDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        23/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Send text message to Host dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           23/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class TextDlg : public CDialog
{
	DECLARE_DYNAMIC(TextDlg)

public:
	TextDlg(CWnd* pParent = NULL);
	virtual ~TextDlg();
	enum { IDD = IDD_TEXT_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedButtonSend();
    afx_msg void OnBnClickedCancel();

    static void* sendTextMessageToHost(void* pvParam);

    cgem::K3API* m_pDrv;
    amcl::mt::Thread* m_thSendTextMsg;
    CString m_sText;
};

#endif // #ifndef TextDlg_h_included