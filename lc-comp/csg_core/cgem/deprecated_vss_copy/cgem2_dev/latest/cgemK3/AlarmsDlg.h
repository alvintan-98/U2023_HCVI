#ifndef AlarmsDlg_h_included
#define AlarmsDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       AlarmsDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        26/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Alarms dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           26/7/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class AlarmsDlg : public CDialog
{
	DECLARE_DYNAMIC(AlarmsDlg)

public:
	AlarmsDlg(CWnd* pParent = NULL);
    virtual ~AlarmsDlg();
	enum { IDD = IDD_ALARMS_DIALOG };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedButtonClearAlarm();

    void fillSetAL();
    
    cgem::K3API* m_pDrv;
    CListBox m_wndSetAlarms;
};

#endif // #ifndef AlarmsDlg_h_included