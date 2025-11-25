#ifndef DateTimeDlg_h_included
#define DateTimeDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       DateTimeDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/Time dialog.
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

class DateTimeDlg : public CDialog
{
	DECLARE_DYNAMIC(DateTimeDlg)

public:
	DateTimeDlg(CWnd* pParent = NULL);
	virtual ~DateTimeDlg();
    enum { IDD = IDD_DATETIME_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    DECLARE_MESSAGE_MAP()

    afx_msg void OnTimer(UINT nIDEvent);
    afx_msg void OnBnClickedButtonGettime();
    afx_msg void OnBnClickedCancel();

    void getDateTime();
    static void* requestTimeFromHost(void* pvParam);
   
    cgem::K3API* m_pDrv;
    amcl::mt::Thread* m_thRequestTime;
};

#endif // #ifndef DateTimeDlg_h_included