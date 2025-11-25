#ifndef PropARAMSAccum_h_included
#define PropARAMSAccum_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSAccum.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS accumulators property dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"

class PropARAMSAccum : public CPropertyPage
{
    typedef struct 
    {
        UINT m_uiProductiveTime;
        UINT m_uiEngineeringTime;
        UINT m_uiNonScheduledTime;
        UINT m_uiStandbyTime;
        UINT m_uiScheduledDowntime;
        UINT m_uiUnscheduledDowntime;
        UINT m_uiDTx100Time;
        UINT m_uiDTx200Time;
        UINT m_ui5300Time;
        UINT m_ui5400Time;
        UINT m_uiDTx600Time;
        UINT m_uiInterruptionPrd;
        UINT m_uiDTEvents;
        UINT m_uiEqInterruptions;
        UINT m_uiTotalFailures;
        UINT m_uiEqFailures;
    } PageData;

	DECLARE_DYNAMIC(PropARAMSAccum)

public:
	PropARAMSAccum();
	virtual ~PropARAMSAccum();
	enum { IDD = IDD_PROP_ARAMS_ACCUM };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL OnApply();
	
    DECLARE_MESSAGE_MAP()
    afx_msg void OnButtonResetAccum();
    afx_msg void OnEditProductiveTime();
    afx_msg void OnEditEngineeringTime();
    afx_msg void OnEditNonScheduledTime();
    afx_msg void OnEditStandbyTime();
    afx_msg void OnEditScheduledDowntime();
    afx_msg void OnEditUnscheduledDowntime();
    afx_msg void OnEditInterruptionPrd();
    afx_msg void OnEditDTx100Time();
    afx_msg void OnEditDTx200Time();
    afx_msg void OnEdit5300Time();
    afx_msg void OnEdit5400Time();
    afx_msg void OnEditDTx600Time();
    afx_msg void OnEditDtEvents();
    afx_msg void OnEditEqInterruptions();
    afx_msg void OnEditTotalFailures();
    afx_msg void OnEditEqFailures();

    void initControls();

    cgem::K3API* m_pDrv;
    UINT m_uiProductiveTime;
    UINT m_uiEngineeringTime;
    UINT m_uiNonScheduledTime;
    UINT m_uiStandbyTime;
    UINT m_uiScheduledDowntime;
    UINT m_uiUnscheduledDowntime;
    UINT m_uiDTx100Time;
    UINT m_uiDTx200Time;
    UINT m_ui5300Time;
    UINT m_ui5400Time;
    UINT m_uiDTx600Time;
    UINT m_uiInterruptionPrd;
    UINT m_uiDTEvents;
    UINT m_uiEqInterruptions;
    UINT m_uiTotalFailures;
    UINT m_uiEqFailures;
    
    PageData  m_OriginalData;
public:
    afx_msg void OnBnClickedButtonUpdateAccums();
};

#endif // #ifndef PropARAMSAccum_h_included