#pragma once
/////////////////////////////////////////////////////////////////////////////
// Name:        
// Purpose:     
// Author:      
// Modified by: 
// Created:     Tue 18 Jan 2011 12:44:39 AMT
// RCS-ID:      
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

#include <wx/textctrl.h>
#include <wx/dialog.h>
#include <wx/button.h>
#include "wx/notebook.h"

class wxNotebook;
class DlgOptionsInstrTab;

#define ID_DIALOG                   10000
#define ID_NOTEBOOK                 10001
#define ID_PANEL_MAIN               10002
#define ID_PANEL_BRKPTS             10006
#define ID_TEXTCTRL_DCVTESTID_TEXT  10007
#define ID_TEXTCTRL_DCVTESTID       10008
#define ID_CHECK_BREAK_ENABLE       10011
#define ID_CHECK_BREAK_ON_TESTID    10012
#define ID_TEXT_TESTID              10013
#define ID_CHECK_BREAK_ON_FAIL      10014
#define ID_CHECK_BREAK_ON_PERCENT   10015
#define ID_EDITB_PERCENT            10016
#define ID_CHOICE1                  10017
#define ID_OPTDLG_BUTTON_OK         10018



#define SYMBOL_OPTIONSDLG_STYLE wxCAPTION|wxRESIZE_BORDER|wxSYSTEM_MENU|wxCLOSE_BOX
#define SYMBOL_OPTIONSDLG_TITLE _("Instrument Specific Options")
#define SYMBOL_OPTIONSDLG_IDNAME ID_DIALOG
#define SYMBOL_OPTIONSDLG_SIZE  wxSize(550, 400)
#define SYMBOL_OPTIONSDLG_POSITION wxDefaultPosition

#ifndef wxCLOSE_BOX
#define wxCLOSE_BOX 0x1000
#endif

class OptionsDlg;

class DoubleTextCtrl : public wxTextCtrl
{
public:
#ifdef UNUSED_SMC_CODE
    DoubleTextCtrl(wxWindow *parent, wxWindowID id, const double &value,
               const wxPoint &pos, const wxSize &size, int style = wxTE_PROCESS_ENTER);
#endif // UNUSED_SMC_CODE
    ~DoubleTextCtrl(){}
private:
    void OnChar(wxKeyEvent& event);
    void OnTextCut(wxClipboardTextEvent & event);
    void OnTextPaste(wxClipboardTextEvent & event);
    void OnKillFocus( wxFocusEvent& event );
    void OnTextEnter( wxCommandEvent& event );

    DECLARE_EVENT_TABLE()
};

class OptionsDlg: public wxDialog
{    
    DECLARE_DYNAMIC_CLASS( OptionsDlg )
    DECLARE_EVENT_TABLE()

public:
    OptionsDlg();
    OptionsDlg( wxWindow* parent, wxWindowID id = SYMBOL_OPTIONSDLG_IDNAME, const wxString& caption = SYMBOL_OPTIONSDLG_TITLE, const wxPoint& pos = SYMBOL_OPTIONSDLG_POSITION, const wxSize& size = SYMBOL_OPTIONSDLG_SIZE, signed int style = SYMBOL_OPTIONSDLG_STYLE );

    bool Create( wxWindow* parent, wxWindowID id = SYMBOL_OPTIONSDLG_IDNAME, const wxString& caption = SYMBOL_OPTIONSDLG_TITLE, const wxPoint& pos = SYMBOL_OPTIONSDLG_POSITION, const wxSize& size = SYMBOL_OPTIONSDLG_SIZE, signed int style = SYMBOL_OPTIONSDLG_STYLE );

    ~OptionsDlg();
    void Init();
    void CreateControls();
    void SetTestId( wxString strTestId );
    bool AreAvailableInstrSpecOptions();
private:

    void OnButtonOkClicked( wxCommandEvent& event );

//    void OnPanelMainUpdateUi( wxUpdateUIEvent& event );


    void OnClose(wxCloseEvent& event);

protected:
    wxNotebook* m_OptionsNotebook;
//    wxPanel* m_panelMain;

    wxButton* m_ButtonOK;

    DlgOptionsInstrTab* m_RfTab;
};



