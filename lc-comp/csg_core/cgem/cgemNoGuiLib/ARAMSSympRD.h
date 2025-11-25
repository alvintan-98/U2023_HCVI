#ifndef ARAMSSympRD_h_included
#define ARAMSSympRD_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSympRD.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        20/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS symptom table row data add/edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           20/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;

class ARAMSSympRD : public wxDialog
{
public:
    ARAMSSympRD(cgemGUIFrm* parent, bool bAddNew);
    virtual ~ARAMSSympRD(void);

    wxString m_sID;
    wxString m_sIndicator;
    wxString m_sText;

private:
    DECLARE_CLASS(ARAMSSympRD)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onOK(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    bool isIndicatorValid(const wxString& sIndicator) const;

    wxTextCtrl* m_txtSympID;
    wxTextCtrl* m_txtSympIndicator;
    wxTextCtrl* m_txtSympText;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef ARAMSSympRD_h_included
