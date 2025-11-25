#ifndef DSDlg_h_included
#define DSDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DSDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    DAtaSet services dialog.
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

class DSDlg : public wxDialog
{
public:
    DSDlg(cgemGUIFrm* parent);
    virtual ~DSDlg();

private:
    DECLARE_CLASS(DSDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onCancel(wxCommandEvent& event);
    void onCloseWindow(wxCloseEvent& event);
    void onButtonDownloadDS(wxCommandEvent& event);
    void onButtonResetDS(wxCommandEvent& event);
    void onButtonUpdateDSDir(wxCommandEvent& event);
    void onButtonDeleteDS(wxCommandEvent& event);
    void onButtonUploadDS(wxCommandEvent& event);

    void onUpdateDSList(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void updateDSList();

    static void* downloadDSFromHost(void* pvParam);

    wxTextCtrl* m_txtDownloadDS;
    wxButton* m_btnDownloadDS;
    wxButton* m_btnResetDS;
    wxButton* m_btnUpdateDSDir;
    wxButton* m_btnDeleteDS;
    wxButton* m_btnUploadDS;
    wxListBox* m_lstDS;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;

    amcl::mt::Thread* m_thDownloadDS;
};

#endif // #ifndef DSDlg_h_included

