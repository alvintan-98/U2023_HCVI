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
//  Created:        2/5/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS substate and symptom selection dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           2/5/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"
#include "ARAMSCtrlTSEM.h"

class cgemGUIFrm;
class wxListCtrl;
class wxListEvent;

class ARAMSStateDlg : public wxDialog
{
public:
    ARAMSStateDlg(cgemGUIFrm* parent);
    virtual ~ARAMSStateDlg();

    wxString m_sSelectedARAMSCode;
    wxString m_sSelectedComment;
    unsigned int m_uiSelectedSymptomID;
    wxString m_sSelectedSymptomText;

private:
    DECLARE_CLASS(ARAMSStateDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onChoiceSubstTable(wxCommandEvent& event);
    void onChoiceSympTable(wxCommandEvent& event);
    
    void onButtonAddSubstTbl(wxCommandEvent& event);
    void onButtonDelSubstTbl(wxCommandEvent& event);

    void onButtonAddSubst(wxCommandEvent& event);
    void onButtonEditSubst(wxCommandEvent& event);
    void onButtonDelSubst(wxCommandEvent& event);

    void onButtonAddSympTbl(wxCommandEvent& event);
    void onButtonDelSympTbl(wxCommandEvent& event);

    void onButtonAddSymp(wxCommandEvent& event);
    void onButtonEditSymp(wxCommandEvent& event);
    void onButtonDelSymp(wxCommandEvent& event);
    void onButtonUnselect(wxCommandEvent& event);
    void onButtonSelect(wxCommandEvent& event);

    void onListSubstItemSelected(wxListEvent& event);
    
    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initControls();
    void fillTables();
    void fillSubstates(const wxString& sTableID);
    void fillSymptoms(const wxString& sTableID);
    
    void getCurSubstTable(wxString& sTableID) const;
    void getCurSympTable(wxString& sTableID) const;

    void setCurSubstTable(const wxString& sTableID);
    void setCurSympTable(const wxString& sTableID);

    bool isSubstExist(cgem::Table* pTbl, const char* pszSubst) const 
        throw (cgem::CGEMErr);
    bool isSymptExist(cgem::Table* pTbl, unsigned int uiSymptID) const
        throw (cgem::CGEMErr);

    static int m_iCurSubstTblSel;
    static int m_iCurSympTblSel;

    wxChoice* m_cboSubstTbl;
    wxButton* m_btnAddSubstTbl;
    wxButton* m_btnDelSubstTbl;
    wxStaticText* m_lblSubstContent;
    wxListCtrl* m_lstSubst;
    wxButton* m_btnAddSubst;
    wxButton* m_btnEditSubst;
    wxButton* m_btnDeleteSubst;
    wxTextCtrl* m_txtComment;
    wxChoice* m_cboSympTbl;
    wxButton* m_btnAddSympTbl;
    wxButton* m_btnDelSympTbl;
    wxStaticText* m_lblSympContent;
    wxListCtrl* m_lstSymp;
    wxButton* m_btnAddSymp;
    wxButton* m_btnEditSymp;
    wxButton* m_btnDeleteSymp;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef ARAMSStateDlg_h_included
