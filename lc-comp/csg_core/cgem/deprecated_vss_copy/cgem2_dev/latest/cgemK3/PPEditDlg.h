#ifndef PPEditDlg_h_included
#define PPEditDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PPEditDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        22/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Program edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           22/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class PPEditDlg : public CDialog
{
	DECLARE_DYNAMIC(PPEditDlg)

public:
	PPEditDlg(CWnd* pParent = NULL);
	virtual ~PPEditDlg();
	enum { IDD = IDD_PPEDIT_DIALOG };
    void setEditorMode(bool bNew)
    {
        m_bNew = bNew;
    }
    CString m_sPPID;
    CString m_sProject;
    CString m_sPrg;

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedButtonBrowse();
    afx_msg void OnBnClickedOk();

    bool processKPJ(const char* pszFileName, char* pszSection);
    void updatePrograms();

    cgem::K3API* m_pDrv;
    CListBox m_wndPrg;
    bool m_bNew;
};

#endif // #ifndef PPEditDlg_h_included