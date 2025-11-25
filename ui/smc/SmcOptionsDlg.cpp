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

//#if defined(__GNUG__) && !defined(NO_GCC_PRAGMA)
//#pragma implementation ""
//#endif


// For compilers that support precompilation, includes "wx/wx.h".
#include "wx/wxprec.h"

//#ifdef __BORLANDC__
//#pragma hdrstop
//#endif

#ifndef WX_PRECOMP
#include "wx/wx.h"
#endif

#include "BaseSharedObject.hxx"
#include "symtab.hxx"
#include "array_typedefs.hxx"
#include "Chrptr1dArray.hxx"
#include "SiteSegmentMap.hxx"
#include "set"
#include "iosfwd"
#include "PinType.hxx"
#include "PinSupport.h"
#include "UDIAGS_ControlLayer.h"

#include "wx/config.h"

#include "SmcOptionsDlg.h"
#include "SmcRoleManager.h"
#include "SmcInstSpec.h"
#include "SmcTesterConfig.h"
#include "SmcInstSpecClient.h"


/*
bool OptionsDlg::m_bFactoryMode = false;
bool OptionsDlg::m_bHaltOnFail = false;
bool OptionsDlg::m_bBreakEnable = false;
bool OptionsDlg::m_bBreakOnFail = false;
wxString OptionsDlg::m_strBreakOnTestId = "";
double OptionsDlg::m_dPercentLimit = 0.0;
*/
IMPLEMENT_DYNAMIC_CLASS( OptionsDlg, wxDialog )

BEGIN_EVENT_TABLE( OptionsDlg, wxDialog )
//    EVT_UPDATE_UI( ID_PANEL_MAIN, OptionsDlg::OnPanelMainUpdateUi )
    EVT_BUTTON( ID_OPTDLG_BUTTON_OK, OptionsDlg::OnButtonOkClicked )
    EVT_CLOSE(OptionsDlg::OnClose)
END_EVENT_TABLE()

OptionsDlg::OptionsDlg()
{
    Init();
}

OptionsDlg::OptionsDlg( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    Init();
    wxSize sz(550, 330);
    Create(parent, id, caption, pos, sz, style);
}

bool OptionsDlg::Create( wxWindow* parent, wxWindowID id, const wxString& caption, const wxPoint& pos, const wxSize& size, signed int style )
{
    SetExtraStyle(wxWS_EX_BLOCK_EVENTS);
    wxDialog::Create( parent, id, caption, pos, size, style );

    CreateControls();
    Centre();
    return true;
}

void OptionsDlg::OnClose(wxCloseEvent& event)
{
    event.Skip();
}

OptionsDlg::~OptionsDlg()
{
}

void OptionsDlg::Init()
{
    m_OptionsNotebook = NULL;
  //  m_panelMain = NULL;
}

void OptionsDlg::CreateControls()
{    
    OptionsDlg* itemDialog1 = this;

    wxBoxSizer* itemBoxSizerMainVert = new wxBoxSizer(wxVERTICAL);
    itemDialog1->SetSizer(itemBoxSizerMainVert);

    m_OptionsNotebook = new wxNotebook( itemDialog1, ID_NOTEBOOK, wxDefaultPosition, wxDefaultSize, wxNB_DEFAULT );
    itemBoxSizerMainVert->Add(m_OptionsNotebook, 1, +wxGROW|wxALL, 5);
 
 //   m_panelMain = new wxPanel( m_OptionsNotebook, ID_PANEL_MAIN, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER|wxTAB_TRAVERSAL );
 //   m_OptionsNotebook->AddPage(m_panelMain, _("Main"));

    if (SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsInstrumentSpecific))
    {
        //instruments specific tabs
        try {
            wxArrayString arrInstr;
            if (SmcInstrSpecClient::getInstance().GetInstruments(arrInstr))
            {
                for (int i = 0; i < arrInstr.GetCount(); ++i)
                {
                    wxPanel* pPanelInstSpec = new wxPanel( m_OptionsNotebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER|wxTAB_TRAVERSAL );
                    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
                    pPanelInstSpec->SetSizer(itemBoxSizer22);

                    InstSpecGrid* pInstSpecGrid = new InstSpecGrid(pPanelInstSpec);
                    itemBoxSizer22->Add(pInstSpecGrid, 0, +wxEXPAND|wxALL, 5);

                    if (!pInstSpecGrid->LoadInstrSpecOption(arrInstr.Item(i)))
                    {
                        continue;
                    }
                    m_OptionsNotebook->AddPage(pPanelInstSpec, arrInstr.Item(i));
                }
            }
        } catch (Cosmos::RuntimeError& err) {
            wxMessageBox(err.getErrorData().getDetail().c_str(),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR,this);
            //std::cout << "pdbClient Error:" << err.getErrorData().getDetail().c_str() << std::endl;
        }
    }
    m_ButtonOK = new wxButton( itemDialog1, ID_OPTDLG_BUTTON_OK, _("OK"), wxDefaultPosition, wxDefaultSize, 0 );
    itemBoxSizerMainVert->Add(m_ButtonOK, 0, +wxALIGN_CENTER|wxALL, 5);

}


//void OptionsDlg::OnPanelMainUpdateUi( wxUpdateUIEvent& event )
//{
//   // m_panelMain->Enable(SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsMain));
//}

void OptionsDlg::OnButtonOkClicked( wxCommandEvent& event )
{
    EndModal(wxID_OK);
}


bool OptionsDlg::AreAvailableInstrSpecOptions()
{
    if (SmcRoleManager::getInstance().IsFeatureAllowed(eOptionsInstrumentSpecific))
    {
        //instruments specific tabs
        try {
            wxArrayString arrInstr;
            if (SmcInstrSpecClient::getInstance().GetInstruments(arrInstr))
            {
                for (int i = 0; i < arrInstr.GetCount(); ++i)
                {
                    wxPanel* pPanelInstSpec = new wxPanel( m_OptionsNotebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxSUNKEN_BORDER|wxTAB_TRAVERSAL );
                    wxBoxSizer* itemBoxSizer22 = new wxBoxSizer(wxVERTICAL);
                    pPanelInstSpec->SetSizer(itemBoxSizer22);

                    InstSpecGrid* pInstSpecGrid = new InstSpecGrid(pPanelInstSpec);
                    itemBoxSizer22->Add(pInstSpecGrid, 0, +wxEXPAND|wxALL, 5);

                    if (!pInstSpecGrid->LoadInstrSpecOption(arrInstr.Item(i)))
                    {
                        continue;
                    }
                    return true;
                }
            }
        } catch (Cosmos::RuntimeError& err) {
            wxMessageBox(err.getErrorData().getDetail().c_str(),"Instrument Specific CAP Error:",wxOK | wxICON_ERROR,this);
            //std::cout << "pdbClient Error:" << err.getErrorData().getDetail().c_str() << std::endl;
            return false;
        }
    }
    else
        return false;
    return false;
}


//////////////////////////////////////////////////////////////////////////////
//      TestIdTextCtrl class implementation
//////////////////////////////////////////////////////////////////////////////

BEGIN_EVENT_TABLE(DoubleTextCtrl, wxTextCtrl)
    EVT_CHAR(DoubleTextCtrl::OnChar)
    EVT_TEXT_CUT(wxID_ANY,   DoubleTextCtrl::OnTextCut)
    EVT_TEXT_PASTE(wxID_ANY, DoubleTextCtrl::OnTextPaste)
    EVT_TEXT_ENTER( wxID_ANY, DoubleTextCtrl::OnTextEnter )
    EVT_KILL_FOCUS( DoubleTextCtrl::OnKillFocus )
END_EVENT_TABLE()

#ifdef UNUSED_SMC_CODE
DoubleTextCtrl::DoubleTextCtrl(wxWindow *parent, wxWindowID id, const double &value,
               const wxPoint &pos, const wxSize &size, int style)
        : wxTextCtrl(parent, id, wxString::Format("%f", value), pos, size, style)
{
}
#endif // UNUSED_SMC_CODE

void DoubleTextCtrl::OnChar(wxKeyEvent& event)
{
    int iKeyCode = event.GetKeyCode();
    if (iKeyCode == '0' ||
        iKeyCode == '1' ||
        iKeyCode == '2' ||
        iKeyCode == '3' ||
        iKeyCode == '4' ||
        iKeyCode == '5' ||
        iKeyCode == '6' ||
        iKeyCode == '7' ||
        iKeyCode == '8' ||
        iKeyCode == '9' ||
        iKeyCode == '.' ||
        iKeyCode == WXK_LEFT ||
        iKeyCode == WXK_RIGHT ||
        iKeyCode == WXK_SPACE ||
        iKeyCode == WXK_DELETE ||
        iKeyCode == WXK_BACK)
    {
        event.Skip();
    }
    return;
}

void DoubleTextCtrl::OnTextCut(wxClipboardTextEvent& event)
{
    return;
}

void DoubleTextCtrl::OnTextPaste(wxClipboardTextEvent& event)
{
    return;
}

void DoubleTextCtrl::OnTextEnter( wxCommandEvent& event )
{
    wxString strVal = GetValue();
    double dVal;
    if (!strVal.ToDouble(&dVal))
    {
        ::wxMessageBox("Incorrect double value.", "Error", wxOK | wxICON_ERROR);
        SetValue("0.0");
        return;
    }
    SetValue(strVal);
}


void DoubleTextCtrl::OnKillFocus( wxFocusEvent& event )
{
    wxString strVal = GetValue();
    double dVal;
    if (!strVal.ToDouble(&dVal))
    {
        ::wxMessageBox("Incorrect double value.", "Error", wxOK | wxICON_ERROR);
        SetValue("0.0");
        return;
    }
    SetValue(strVal);
}

