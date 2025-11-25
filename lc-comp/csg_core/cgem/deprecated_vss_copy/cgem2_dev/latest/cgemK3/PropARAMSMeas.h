#ifndef PropARAMSMeas_h_included
#define PropARAMSMeas_h_included
#include "afxcmn.h"
//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSMeas.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        2/3/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    RAM measurement metrics dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/3/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

class PropARAMSMeas : public CPropertyPage
{
	DECLARE_DYNAMIC(PropARAMSMeas)
public:
	PropARAMSMeas();
	virtual ~PropARAMSMeas();
    enum { IDD = IDD_PROP_ARAMS_MEAS };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
	DECLARE_MESSAGE_MAP()
    afx_msg void OnButtonUpdateRamMeas();
   
    void initMeasList();
    void meas();
    void insertValue(int iIndex, const char* pszMetric, const char* pszValue);
    void insertGroup(int iIndex, const char* pszGroupName);

    cgem::K3API* m_pDrv;
    CListCtrl m_lstMetric;
};

#endif // #ifndef PropARAMSMeas_h_included
