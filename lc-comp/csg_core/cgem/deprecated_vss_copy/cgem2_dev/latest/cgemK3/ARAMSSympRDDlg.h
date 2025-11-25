#ifndef ARAMSSympRDDlg_h_included
#define ARAMSSympRDDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSympRDDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        14/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS symptom table row data add/edit dialog.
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

class ARAMSSympRDDlg : public CDialog
{
	DECLARE_DYNAMIC(ARAMSSympRDDlg)

public:
	ARAMSSympRDDlg(CWnd* pParent = NULL);
    ARAMSSympRDDlg(UINT uiID,
        const char* pszText, const char* pszIndicator, 
        CWnd* pParent = NULL);

	virtual ~ARAMSSympRDDlg();
	enum { IDD = IDD_ARAMS_SYMPTOM_RD_DIALOG };

    
    UINT getID()
    {
        return m_uiID;
    }

    const CString& getText()
    {
        return m_sText;
    }

    const CString& getIndicator()
    {
        return m_sIndicator;
    }

protected:
	virtual BOOL OnInitDialog();
    virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnBnClickedOk();
        
    void init();
    bool isIndicatorValid(const CString& sIndicator) const;
   
    UINT m_uiID;

    cgem::K3API* m_pDrv;
    CString m_sText;
    CString m_sIndicator;
    bool m_bAddNew;
};

#endif // #ifndef ARAMSSympRDDlg_h_included
