#ifndef ARAMSSubstRDDlg_h_included
#define ARAMSSubstRDDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSubstRDDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS susbstate row data enter/edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           14/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"
#include "ARAMSCtrlK3.h"

class ARAMSSubstRDDlg : public CDialog
{
	DECLARE_DYNAMIC(ARAMSSubstRDDlg)
public:
	ARAMSSubstRDDlg(CWnd* pParent = NULL);

    ARAMSSubstRDDlg(const char* pszCode,
        const char* pszText, CWnd* pParent = NULL);
	
    virtual ~ARAMSSubstRDDlg();
	enum { IDD = IDD_ARAMS_SUBSTATE_RD_DIALOG };

    const CString& getCode()
    {
        return m_sCode;
    }

    const CString& getText()
    {
        return m_sText;
    }

protected:
	virtual BOOL OnInitDialog();
    virtual void DoDataExchange(CDataExchange* pDX);
    DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedOk();

    void init();
    bool isCodeValid(const CString& sCode) const;
    bool isTextValid(const CString& sText) const;
    bool isCodeTextValid(const CString& sCode, 
        const CString& sText) const;

    cgem::K3API* m_pDrv;
    CString m_sCode;
    CString m_sText;
    bool m_bAddNew;
};

#endif // #ifndef ARAMSSubstRDDlg_h_included
