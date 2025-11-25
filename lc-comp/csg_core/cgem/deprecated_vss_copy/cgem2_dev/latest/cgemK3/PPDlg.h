#ifndef PPDlg_h_included
#define PPDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PPDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Programs Editor dialog.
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

#include "K3API.h"

class PPDlg : public CDialog
{
	DECLARE_DYNAMIC(PPDlg)

public:
	PPDlg(CWnd* pParent = NULL);
	virtual ~PPDlg();
	enum { IDD = IDD_PP_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedButtonPpDownload();
    afx_msg void OnBnClickedButtonNewPp();
    afx_msg void OnBnClickedButtonEditPp();
    afx_msg void OnBnClickedButtonDeletePp();
    afx_msg void OnBnClickedButtonUploadPp();
    afx_msg void OnBnClickedCancel();
    afx_msg void OnBnClickedOk();
    afx_msg void OnLbnDblclkListPpid();

    void updatePPIDList();
    
    static void* downloadPPFromHost(void* pvParam);
    static void* uploadPPToHost(void* pvParam);

    cgem::K3API* m_pDrv;
    amcl::mt::Thread* m_thDownloadPP;
    amcl::mt::Thread* m_thUploadPP;
    CString m_sPPID;
    CString m_sCurPPID;
};

#endif // #ifndef PPDlg_h_included