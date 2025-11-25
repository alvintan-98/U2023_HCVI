#ifndef DSDlg_h_included
#define DSDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       DSDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        17/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Dataset transfer services dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           17/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class DSDlg : public CDialog
{
	DECLARE_DYNAMIC(DSDlg)

public:
	DSDlg(CWnd* pParent = NULL);
	virtual ~DSDlg();
	enum { IDD = IDD_DATASET_DIALOG };

protected:
    virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedButtonUploadDs();
    afx_msg void OnBnClickedButtonResetDs();
    afx_msg void OnBnClickedButtonUpdateContent();
    afx_msg void OnBnClickedButtonShowFolder();
    afx_msg void OnBnClickedButtonDsDownload();
    afx_msg void OnBnClickedCancel();

    void updateDSList();

    static void* downloadDSFromHost(void* pvParam);

    cgem::K3API* m_pDrv;
    amcl::mt::Thread* m_thDownloadDS;
    CString m_sDSName;
};

#endif // #ifndef DSDlg_h_included