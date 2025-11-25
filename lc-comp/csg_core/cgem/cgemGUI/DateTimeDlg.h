#ifndef DateTimeDlg_h_included
#define DateTimeDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       DateTimeDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        6/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Date/time dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           6/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;

class DateTimeDlg : public wxDialog
{
public:
    DateTimeDlg(cgemGUIFrm* parent);
    virtual ~DateTimeDlg();

private:
    DECLARE_CLASS(DateTimeDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onCancel(wxCommandEvent& event);
    void onCloseWindow(wxCloseEvent& event);
    void onTimer(wxTimerEvent& event);
    void onButtonGetDateTime(wxCommandEvent& event);

    void getDateTime();
    
    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    static void* requestTimeFromHost(void* pvParam);

    wxTextCtrl* m_txtEquipDate;
    wxTextCtrl* m_txtEquipTime;
    wxTextCtrl* m_txtGemDateTime;

    wxButton* m_btnGetDateTime;
    wxButton* m_btnClose;

    wxTimer* m_pTimer;

    cgemGUIFrm* m_pParent;

    cgem::EquipCtrl* m_pDrv;
    amcl::mt::Thread* m_thRequestTime;
};

#endif // #ifndef DateTimeDlg_h_included
