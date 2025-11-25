#ifndef cgemD10OptDlg_h_included
#define cgemD10OptDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       cgemD10OptDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia
//
//  Created:        21/7/2006 (dd/mm/yyyy)
//
//  Author:         Armen Margaryan
//
//  Description:    cgemD10 options dialog.
//
//-----------------------------------------------------------------------------
//
//  Modification history (dd/mm/yyyy):
//
//  Date:           21/7/2006
//  Author:         Armen Margaryan
//  Comment:        Initial submission.
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

const int ID_TEXT_LOG_LINES         = 10020;
const int ID_TEXT_REFRESH_INTERVAL  = 10021;

class cgemD10Frm;
class cgemD10Cfg;

class cgemD10OptDlg : public wxDialog
{
public:
    cgemD10OptDlg(cgemD10Frm* parent, cgemD10Cfg* pCFG);
    virtual ~cgemD10OptDlg();

private:

    typedef struct 
    {
        int m_iLOG_LINES;
        int m_iREFRESH_INTERVAL;
    } PageData;

    DECLARE_CLASS(cgemD10OptDlg)
    // any class wishing to process wxWindows events must use this macro
    DECLARE_EVENT_TABLE()

    void onOK(wxCommandEvent& event);

    wxSizer* InitView(wxWindow* parent, bool bFit = true, 
        bool bSetSizer = true);

    void initLogOptions();
    void setFieldsLen();

    void getData(cgemD10Cfg* pCFG);
    void setData(cgemD10Cfg* pCFG);

    wxTextCtrl* m_txtLogLines;
    wxTextCtrl* m_txtLogRefreshInterval;


    cgemD10Frm* m_pParent;
    cgemD10Cfg* m_pCFG;

    PageData m_OriginalData;
};

#endif // #ifndef cgemD10OptDlg_h_included
