#ifndef PropARAMSData_h_included
#define PropARAMSData_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       PropARAMSData.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS data property page.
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

class PropARAMSData : public CPropertyPage
{
	DECLARE_DYNAMIC(PropARAMSData)

public:
	PropARAMSData();
	virtual ~PropARAMSData();
    enum { IDD = IDD_PROP_ARAMS_DATA };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);
    virtual BOOL OnInitDialog();
    virtual BOOL OnApply();
    DECLARE_MESSAGE_MAP()
    afx_msg void OnEnChangeEditEquipmentName();

    void initControls();

    cgem::K3API* m_pDrv;
    CString m_sEquipName;
};

#endif // #ifndef PropARAMSData_h_included