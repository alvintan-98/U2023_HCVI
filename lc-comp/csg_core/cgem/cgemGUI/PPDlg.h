#ifndef PPDlg_h_included
#define PPDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       PPDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        7/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Programs managment dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           7/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;

class PPDlg : public wxDialog
{
public:
    PPDlg(cgemGUIFrm* parent);
    virtual ~PPDlg();

private:
    DECLARE_CLASS(PPDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onCancel(wxCommandEvent& event);
    void onCloseWindow(wxCloseEvent& event);
    void onButtonDownloadPP(wxCommandEvent& event);
    void onButtonNewPP(wxCommandEvent& event);
    void onButtonEditPP(wxCommandEvent& event);
    void onButtonDeletePP(wxCommandEvent& event);
    void onButtonUploadPP(wxCommandEvent& event);
    void onUpdatePPList(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

	void updatePPIDList();

    static void* downloadPPFromHost(void* pvParam);
    static void* uploadPPToHost(void* pvParam);

    wxTextCtrl* m_txtDownloadPP;
    wxButton* m_btnDownloadPP;
    wxButton* m_btnNewPP;
    wxButton* m_btnEditPP;
    wxButton* m_btnDeletePP;
    wxButton* m_btnUploadPP;
    wxListBox* m_lstPPID;

	cgemGUIFrm* m_pParent;
	cgem::EquipCtrl* m_pDrv;

    amcl::mt::Thread* m_thDownloadPP;
    amcl::mt::Thread* m_thUploadPP;
};

#endif // #ifndef PPDlg_h_included
