#ifndef NewLotDlg_h_included
#define NewLotDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       NewLotDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        31/3/2005 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    New lot parameters dilaog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           31/3/2005
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "fademoApp.h"

#define ID_GROUP_NLTYPE 10000
#define ID_LOTID 10002
#define ID_WAFERID 10003
#define ID_WAFERNUM 10004
#define ID_MISWAFER 10005
#define ID_OK 10006
#define ID_CANCEL 10007

class NewLotDlg : public wxDialog
{
public:
	NewLotDlg(wxWindow *parent, const wxString& title);
	
    virtual ~NewLotDlg();

    int getType()
    {
        return m_rdType->GetSelection();
    }

    wxString getLotID()
    {
        return m_txtLotID->GetValue();
    }
    
    wxString getWaferID()
    {
        return m_txtWaferID->GetValue();
    }

    int getWafersCount()
    {
        return atoi(m_txtWafersCount->GetValue().c_str());
    }
    
    wxString getMissingWafers()
    {
        return m_txtMisWafers->GetValue();
    }

private:
    wxSizer* InitView(wxWindow *parent, bool call_fit = TRUE, 
        bool set_sizer = TRUE);

    void OnOK(wxCommandEvent& event);
    void OnCancel(wxCommandEvent& event);
    void OnChangeType(wxCommandEvent& event);

     DECLARE_CLASS(NewLotDlg)
    // any class wishing to process wxWidgets 
    // events must use this macro
    
    DECLARE_EVENT_TABLE()

    wxRadioBox*     m_rdType;
    wxTextCtrl*     m_txtLotID;
    wxTextCtrl*     m_txtWaferID;
    wxTextCtrl*     m_txtWafersCount;
    wxTextCtrl*     m_txtMisWafers;
    wxButton*       m_btnOk;
    wxButton*       m_btnCancel;

};

#endif // #ifndef NewLotDlg_h_included
