#ifndef PPEditDlg_h_included
#define PPEditDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       PPEditDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/4/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    Process Program Editor dialog.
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
class wxStyledTextCtrl;

class PPEditDlg : public wxDialog
{
public:
    PPEditDlg(cgemGUIFrm *parent, bool bNew);
    virtual ~PPEditDlg();

    wxString m_sPPID;
    wxString m_sPPContent;

private:
    DECLARE_CLASS(PPEditDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()
    void onOK(wxCommandEvent& event);
    
    void InitDialog();
    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initPPContentWindow();

    wxTextCtrl* m_txtPPName;
    wxStyledTextCtrl* m_txtPPContent;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
    bool m_bNew;
};

#endif // #ifndef PPEditDlg_h_included
