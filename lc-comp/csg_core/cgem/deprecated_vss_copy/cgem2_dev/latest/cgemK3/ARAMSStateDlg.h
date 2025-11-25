#ifndef ARAMSStateDlg_h_included
#define ARAMSStateDlg_h_included
//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSStateDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/8/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS substate and symptom selection dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/8/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "K3API.h"
#include "afxwin.h"

#include "Table.h"
#include "TableMgr.h"
#include "ARAMSCtrlK3.h"

class ARAMSStateDlg : public CDialog
{
	DECLARE_DYNAMIC(ARAMSStateDlg)

public:
	ARAMSStateDlg(CWnd* pParent = NULL);
	virtual ~ARAMSStateDlg();
	enum { IDD = IDD_ARAMS_STATE_DIALOG };

    const CString& getSelectedARAMSCode() const
    {
        return m_sSelectedARAMSCode;
    }
    const CString& getSelectedComment() const
    {
        return m_sSelectedComment;
    }
    unsigned int getSelectedSymptomID() const
    {
        return m_uiSelectedSymptomID;
    }
    const CString& getSelectedSymptomText() const
    {
        return m_sSelectedSymptomText;
    }

protected:
	virtual BOOL OnInitDialog();
    virtual void DoDataExchange(CDataExchange* pDX);
	DECLARE_MESSAGE_MAP()
    afx_msg void OnButtonAddAramsState();
    afx_msg void OnButtonEditAramsState();
    afx_msg void OnButtonDeleteAramsState();
    afx_msg void OnButtonAddSymptom();
    afx_msg void OnButtonEditSymptom();
    afx_msg void OnButtonDeleteSymptom();
    afx_msg void OnBnClickedOk();
    afx_msg void OnBnClickedCancel();
    afx_msg void OnButtonUnselect();
    afx_msg void OnCbnSelchangeComboSubstTables();
    afx_msg void OnCbnSelchangeComboSymptTables();
    afx_msg void OnButtonAddStateTbl();
    afx_msg void OnButtonDeleteStateTbl();
    afx_msg void OnButtonAddSymtpTbl();
    afx_msg void OnButtonDeleteSymtpTbl();
    afx_msg void OnLvnItemchangedListAramsStates(NMHDR *pNMHDR, LRESULT *pResult);

    void initControls();

    cgem::K3API* m_pDrv;
    CListCtrl m_lstARAMSStates;
    CListCtrl m_lstARAMSSymp;
    CString m_sComment;
    CComboBox m_cboSubstTbl;
    CComboBox m_cboSymptTbl;
    CEdit m_wndComment;

    CString m_sSelectedARAMSCode;
    CString m_sSelectedComment;
    unsigned int m_uiSelectedSymptomID;
    CString m_sSelectedSymptomText;

private:
    
    void fillTables();
    void fillSubstates(const char* pszTblID);
    void fillSymptoms(const char* pszTblID);
    
    void setCurSubstateTable(const char* pszTblID);
    void getCurSubstateTable(CString& sTableID) const;

    void setCurSymptomTable(const char* pszTblID);
    void getCurSymptomTable(CString& sTableID) const;

    bool isSubstExist(cgem::Table* pTbl, const char* pszSubst) const 
        throw (cgem::CGEMErr);
    bool isSymptExist(cgem::Table* pTbl, unsigned int uiSympt) const
        throw (cgem::CGEMErr);

    static int m_iCurSubstateTblSel;
    static int m_iCurSymptomTblSel;
};

#endif // #ifndef ARAMSStateDlg_h_included
