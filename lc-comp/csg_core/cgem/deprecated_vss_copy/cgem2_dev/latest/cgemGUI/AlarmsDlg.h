#ifndef AlarmsDlg_h_included
#define AlarmsDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       AlarmsDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        12/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Clear alarms dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           12/4/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;

class AlarmsDlg : public wxDialog
{
public:
    AlarmsDlg(cgemGUIFrm* parent);
    virtual ~AlarmsDlg();

private:
    DECLARE_CLASS(AlarmsDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void OnButtonClearAlarm(wxCommandEvent& event);
    
    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void fillSetAL();

    wxButton* m_btnClearAlarms;
    wxListBox* m_lstAlarms;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef AlarmsDlg_h_included

