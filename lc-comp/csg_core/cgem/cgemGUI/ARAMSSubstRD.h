#ifndef ARAMSSubstRD_h_included
#define ARAMSSubstRD_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       ARAMSSubstRD.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        19/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    ARAMS susbstate row data enter/edit dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           19/6/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "EquipCtrl.h"

class cgemGUIFrm;

class ARAMSSubstRD : public wxDialog
{
public:
    ARAMSSubstRD(cgemGUIFrm* parent, bool bAddNew);
    virtual ~ARAMSSubstRD(void);

    wxString m_sCode;
    wxString m_sText;

private:
    DECLARE_CLASS(ARAMSSubstRD)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onOK(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    bool isCodeValid(const wxString& sCode) const;
    bool isTextValid(const wxString& sText) const;
    bool isCodeTextValid(const wxString& sCode, 
        const wxString& sText) const;

    wxTextCtrl* m_txtSubstCode;
    wxTextCtrl* m_txtSubstText;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef ARAMSSubstRD_h_included
