#ifndef AboutDlg_h_included
#define AboutDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       AboutDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        9/6/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    About dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           9/6/2006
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

class AboutDlg : public wxDialog
{
public:
    AboutDlg(cgemGUIFrm* parent);
    virtual ~AboutDlg(void);

private:
    DECLARE_CLASS(DateTimeDlg)
    // any class wishing to process wxWindows events must use this macro
    //DECLARE_EVENT_TABLE()

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initVersionsWnd();
    void fillVersionsWnd();

    wxListCtrl* m_lstVersions;

    cgemGUIFrm* m_pParent;
    cgem::EquipCtrl* m_pDrv;
};

#endif // #ifndef AboutDlg_h_included
