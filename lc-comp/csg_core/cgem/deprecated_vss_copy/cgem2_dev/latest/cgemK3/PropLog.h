#ifndef PropLog_h_included
#define PropLog_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropLog.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/9/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Log property page.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/9/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"
#include "cgemK3Dlg.h"

class PropLog : public CPropertyPage
{
    typedef LogInfo PageData;

	DECLARE_DYNAMIC(PropLog)

public:
	PropLog();
	virtual ~PropLog();
	enum { IDD = IDD_PROP_LOG_DIALOG };

protected:
	virtual BOOL OnInitDialog();
    virtual BOOL OnApply();
    virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedRadioEnableFileLog();
    afx_msg void OnBnClickedRadioDisableFileLog();
    afx_msg void OnBnClickedCheckOverwriteLog();
    afx_msg void OnEnChangeEditMaxFileLogSize();
    afx_msg void OnBnClickedRadioEnableScreenLog();
    afx_msg void OnBnClickedRadioDisableScreenLog();
    afx_msg void OnEnChangeEditMaxLogLines();

    void initControls();
    cgem::K3API* m_pDrv;

    int  m_iEnableFileLog;
    int  m_iEnableScreenLog;
    UINT m_uiMaxLogSize;
    BOOL m_bOverwriteLog;
    UINT m_uiMaxLogLines;

    PageData  m_OriginalData;
    PageData  m_UserData;
};

#endif // #ifndef PropLog_h_included