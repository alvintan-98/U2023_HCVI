#ifndef DBDlg_h_included
#define DBDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DBDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Data Collection viewer dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;
class wxListCtrl;

class DBDlg : public wxDialog
{
public:
    DBDlg(cgemGUIFrm* parent);
    virtual ~DBDlg();

private:
    DECLARE_CLASS(DBDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onButtonUpdateVars(wxCommandEvent& event);
    void onButtonEC(wxCommandEvent& event);
    void onButtonSV(wxCommandEvent& event);
    void onButtonDV(wxCommandEvent& event);
    void onButtonAL(wxCommandEvent& event);
    void onButtonCE(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void removeAllItems();
    void fillEC();
    void fillSV();
    void fillDV();
    void fillAL();
    void fillCE();
    
    wxStaticBox* m_boxTitle;
    wxSizer* m_boxList;
    wxButton* m_btnUpdateVars;
    wxListCtrl* m_lstVars;
    wxRadioButton* m_rbEC;
    wxRadioButton* m_rbSV;
    wxRadioButton* m_rbDV;
    wxRadioButton* m_rbAL;
    wxRadioButton* m_rbCE;
    int m_iType;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef DBDlg_h_included

