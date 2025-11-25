#ifndef PropStartupDlg_h_included
#define PropStartupDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropStartupDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM startup properties dialog.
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

class PropStartupDlg : public CPropertyPage
{
    typedef struct 
    {
        cgem::eCGCommState	    m_InitCommState;
        cgem::eCGControlState	m_OffLineSubstate;
        cgem::eCGControlState   m_OnlineFailedSubstate;
        cgem::eCGControlState   m_OnlineSubstate;
        UINT		            m_InitControlState;
        UINT                    m_EstabCommTimer;
        UINT                    m_PollDelay;
        UINT                    m_LimitsDelay;
    } PageData;

	DECLARE_DYNAMIC(PropStartupDlg)

public:
	PropStartupDlg();
	virtual ~PropStartupDlg();
	enum { IDD = IDD_PROP_STARTUP_DIALOG };

protected:
    virtual BOOL OnInitDialog();
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnApply();
	DECLARE_MESSAGE_MAP()

    afx_msg void OnBnClickedRadioCommEnable();
    afx_msg void OnBnClickedRadioCommDisable();
    afx_msg void OnBnClickedRadioCntlOnline();
    afx_msg void OnBnClickedRadioCntlOffline();
    afx_msg void OnBnClickedRadioOffsubstEquipOffline();
    afx_msg void OnBnClickedRadioOffsubstAttOnline();
    afx_msg void OnBnClickedRadioOffsubstHostOffline();
    afx_msg void OnBnClickedRadioOnsubstLocal();
    afx_msg void OnBnClickedRadioOnsubstRemote();
    afx_msg void OnBnClickedRadioOnfsubstEquipOffline();
    afx_msg void OnBnClickedRadioOnfsubstHostOffline();
    afx_msg void OnEnChangeEditCommTimer();
    afx_msg void OnEnChangeEditLimDelay();
    afx_msg void OnEnChangeEditPollDelay();

    void initControls();

    cgem::K3API* m_pDrv;

    int m_iCommState;
    int m_iControlState;
    int m_iOfflineSubst;
    int m_iOnlineSubst;
    int m_iOnlineFailed;
    
    UINT m_uiCommTimer;
    UINT m_uiLimitsDelay;
    UINT m_uiPollDelay;

    PageData m_OriginalData;
    PageData m_UserData;
};

#endif // #ifndef PropStartupDlg_h_included