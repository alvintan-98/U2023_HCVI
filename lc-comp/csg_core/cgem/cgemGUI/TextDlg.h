#ifndef TextDlg_h_included
#define TextDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       TextDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        13/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Text message send dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           13/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "cgemGUIFrm.h"

class TextDlg : public wxDialog
{
public:
    TextDlg(cgemGUIFrm* parent);
    virtual ~TextDlg();

private:
    DECLARE_CLASS(TextDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onCancel(wxCommandEvent& event);
    void onCloseWindow(wxCloseEvent& event);
    void onButtonSendMsg(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    static void* sendTextMessageToHost(void* pvParam);

    wxButton* m_btnSendMsg;
    wxTextCtrl* m_txtMsg;

    cgemGUIFrm* m_pParent;

    cgem::EquipCtrl* m_pDrv;
    amcl::mt::Thread* m_thSendTextMsg;
};

#endif // #ifndef TextDlg_h_included
