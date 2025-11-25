#ifndef PropOtherDlg_h_included
#define PropOtherDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropOtherDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        24/7/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    GEM other settings dialog.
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

class PropOtherDlg : public CPropertyPage
{
    typedef struct 
    {
        BOOL    m_bConfigSpool;	
        BOOL	m_bOverWriteSpool;
        UINT	m_uiMaxSpoolTransmit;
        BOOL	m_bEvtAnnot;	
        BOOL    m_bWBitS6;
        BOOL    m_bWBitS5;
        BOOL    m_bDateTime12Byte;
    } PageData;

	DECLARE_DYNAMIC(PropOtherDlg)

public:
	PropOtherDlg();
	virtual ~PropOtherDlg();
	enum { IDD = IDD_PROP_OTHER_DIALOG };

protected:
    virtual BOOL OnInitDialog();
    virtual BOOL OnApply();
	virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedRadioUseSpool();
    afx_msg void OnBnClickedRadioDisableSpool();
    afx_msg void OnEnChangeEditMaxSpoolTransmit();
    afx_msg void OnBnClickedCheckOverwriteSpool();
    afx_msg void OnBnClickedCheckEvtWbit();
    afx_msg void OnBnClickedCheckEvtAnnotated();
    afx_msg void OnBnClickedCheckAlarmWbit();
    afx_msg void OnBnClickedRadioDt12();
    afx_msg void OnBnClickedRadioDt16();

    void initControls();

    cgem::K3API* m_pDrv;
    
    BOOL m_bWBitS5;
    BOOL m_bWBitS6;
    BOOL m_bEvtAnnot;
    BOOL m_bOverwriteSpool;
    UINT m_uiMaxSpoolTransmit;
    int  m_iUseSpool;
    int  m_iDateTime12Byte;

    PageData  m_OriginalData;
    PageData  m_UserData;
};

#endif // #ifndef PropOtherDlg_h_included