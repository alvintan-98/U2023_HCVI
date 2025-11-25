#ifndef TableDlg_h_included
#define TableDlg_h_included
#include "afxwin.h"
//-----------------------------------------------------------------------------
//
//  Workfile:       TableDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/1/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Used to create a table.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/1/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class TableDlg : public CDialog
{
	DECLARE_DYNAMIC(TableDlg)

public:
	TableDlg(CWnd* pParent = NULL);   // standard constructor
	virtual ~TableDlg();

	enum { IDD = IDD_TABLE_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV support

	DECLARE_MESSAGE_MAP()
public:
    CString m_sTblType;
    CString m_sTblID;
    CEdit m_wndTblType;
    CEdit m_wndTblID;
    afx_msg void OnEnChangeEditId();
    afx_msg void OnBnClickedOk();
};

#endif // #ifndef TableDlg_h_included