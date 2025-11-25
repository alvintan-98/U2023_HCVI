#ifndef LogFiltersDlg_h_included
#define LogFiltersDlg_h_included

//-----------------------------------------------------------------------------
//
//  Workfile:       LogFiltersDlg.h
//
//-----------------------------------------------------------------------------
//
//  Copyright(c)    Credence Systems Armenia 2004
//
//  Version:        1.0
//
//  Date:           30/4/2004
//
//  Author:         Armen Margaryan
//
//  Description:    Log filters dialog
//
//-----------------------------------------------------------------------------
//
//  Modification history:
//
//  Date:           30/4/2004
//  Author:         Armen Margaryan
//  Comment:        Initial submission
//
//-----------------------------------------------------------------------------

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "stdwx.h"
#include "fademoApp.h"

#define ID_BUTTON_CLOSE  10001
#define ID_CHECKBOX_INFO 10002
#define ID_CHECKBOX_WARN 10003
#define ID_CHECKBOX_PERR 10004
#define ID_CHECKBOX_SERR 10005
#define ID_CHECKBOX_OERR 10006
#define ID_CHECKBOX_DI01 10007
#define ID_CHECKBOX_DI02 10008
#define ID_CHECKBOX_DI03 10009
#define ID_CHECKBOX_DI04 10010
#define ID_CHECKBOX_DI05 10011

/**
* Class represents a Log filters dialog
*/
class LogFiltersDlg : public wxDialog
{
public:

    /**
    * Constructor
    *
    * @param    title reference to const wxString object contains
    *           application's main window title string.
    *
    * @param    pos reference to const wxPoint object, contains
    *           application's main window left top coordinate.
    *
    * @param    size reference to const wxSize object, contains
    *           application's main window height and width.
    */
	LogFiltersDlg(const wxString& title, const wxPoint& pos, 
        const wxSize& size);
    
    /**
    * Destructor
    */
	virtual ~LogFiltersDlg();

private:
    wxSizer* InitView(wxWindow *parent, bool call_fit = TRUE, 
        bool set_sizer = TRUE);

    void OnButtonClose(wxCommandEvent& event);

    DECLARE_CLASS(LogFiltersDlg)
    // any class wishing to process wxWidgets 
    // events must use this macro
    
    DECLARE_EVENT_TABLE()

    wxCheckBox* m_chkINFO;
    wxCheckBox* m_chkWARN;
    wxCheckBox* m_chkPERR;
    wxCheckBox* m_chkSERR;
    wxCheckBox* m_chkOERR;
    wxCheckBox* m_chkDI01;
    wxCheckBox* m_chkDI02;
    wxCheckBox* m_chkDI03;
    wxCheckBox* m_chkDI04;
    wxCheckBox* m_chkDI05;
};

#endif // #ifndef LogFiltersDlg_h_included
