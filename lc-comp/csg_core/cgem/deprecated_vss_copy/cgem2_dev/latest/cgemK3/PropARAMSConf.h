#ifndef PropARAMSConf_h_included
#define PropARAMSConf_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSConf.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        11/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS configuration data property page.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           11/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class PropARAMSConf : public CPropertyPage
{
    typedef struct 
    {
        BOOL    m_bEngInterrupt;	
        BOOL	m_bEngRecovery;
        BOOL	m_bPrdRecovery;
        BOOL	m_bSBRecovery;	
        char	m_chPowerupState;	
        BOOL	m_bSubstateSelect;	
    } PageData;

	DECLARE_DYNAMIC(PropARAMSConf)

public:
	PropARAMSConf();
	virtual ~PropARAMSConf();
	enum { IDD = IDD_PROP_ARAMS_CONF };

protected:
    virtual BOOL OnInitDialog();
    virtual BOOL OnApply();
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedRadioDisableEngInterrupt();
    afx_msg void OnBnClickedRadioEnableEngInterrupt();
    afx_msg void OnBnClickedRadioDisableEngRecovery();
    afx_msg void OnBnClickedRadioEnableEngRecovery();
    afx_msg void OnBnClickedRadioDisablePrdRecovery();
    afx_msg void OnBnClickedRadioEnablePrdRecovery();
    afx_msg void OnBnClickedRadioDisableSbRecovery();
    afx_msg void OnBnClickedRadioEnableSbRecovery();
    afx_msg void OnBnClickedRadioPowerupSb();
    afx_msg void OnBnClickedRadioPowerupUd();
    afx_msg void OnBnClickedRadioDisableSubstateSelect();
    afx_msg void OnBnClickedRadioEnableSubstateSelect();

    void initControls();

    cgem::K3API* m_pDrv;
    
    int m_iEngInterrupt;
    int m_iEngRecovery;
    int m_iPrdRecovery;
    int m_iSBRecovery;	
    int m_iPowerupState;	
    int m_iSubstateSelect;	

    PageData m_OriginalData;
    PageData m_UserData;
};

#endif // #ifndef PropARAMSConf_h_included