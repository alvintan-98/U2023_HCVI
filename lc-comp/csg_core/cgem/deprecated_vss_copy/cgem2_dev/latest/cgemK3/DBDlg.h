#ifndef DBDlg_h_included
#define DBDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       DBDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM database dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           24/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class DBDlg : public CDialog
{
	DECLARE_DYNAMIC(DBDlg)

public:
	DBDlg(CWnd* pParent = NULL);
	virtual ~DBDlg();
	enum { IDD = IDD_DB_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()

    afx_msg void OnBnClickedRadioEc();
    afx_msg void OnBnClickedRadioSv();
    afx_msg void OnBnClickedRadioDv();
    afx_msg void OnBnClickedRadioAl();
    afx_msg void OnBnClickedRadioCe();
    afx_msg void OnBnClickedButtonUpdate();
    afx_msg void OnBnClickedCancel();

    void removeAllItems();
    void fillEC();
    void fillSV();
    void fillDV();
    void fillAL();
    void fillCE();

    cgem::K3API* m_pDrv;
    int m_iType;
    CListCtrl m_ListObj;
};

#endif // #ifndef DBDlg_h_included
