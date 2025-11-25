/////////////////////////////////////////////////////////////////////////////
// Name:        tt_fdrepgg.cpp
// Purpose:     Find/Replace dialogs
// Author:      Albina Abrahamyan//AA.
// Modified by:
// Created:     
// RCS-ID:
// Copyright:   
// Licence:     
/////////////////////////////////////////////////////////////////////////////

// ============================================================================
// declarations
// ============================================================================

// ----------------------------------------------------------------------------
// headers
// ----------------------------------------------------------------------------

// For compilers that support precompilation, includes "wx.h".
#include "wx/wxprec.h"

#ifdef __BORLANDC__
    #pragma hdrstop
#endif

#if wxUSE_FINDREPLDLG

#include "wx/sizer.h"

#include <wx/button.h>
#include <wx/checkbox.h>
#include <wx/radiobox.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/combobox.h>
#include <wx/settings.h>
#include <wx/statbox.h>

#include "tt_fdrepdlg.h"

// ----------------------------------------------------------------------------
// constants
// ----------------------------------------------------------------------------

// ============================================================================
// implementation
// ============================================================================


 
#define REUSE_COUNT 7

IMPLEMENT_DYNAMIC_CLASS(TTFindReplaceDialog, wxFindReplaceDialog)

DEFINE_EVENT_TYPE(wxEVT_COMMAND_FIND_REPLACE_FIND)

BEGIN_EVENT_TABLE(TTFindReplaceDialog, wxFindReplaceDialog)
    EVT_BUTTON(ID_BUTTON_FIND, TTFindReplaceDialog::OnFind)
    EVT_BUTTON(ID_BUTTON_REPLACE, TTFindReplaceDialog::OnReplace)
    EVT_BUTTON(ID_BUTTON_REPLACE_FIND, TTFindReplaceDialog::OnReplaceFind)
    EVT_BUTTON(ID_BUTTON_REPLACE_ALL, TTFindReplaceDialog::OnReplaceAll)
    EVT_BUTTON(ID_BUTTON_CLOSE, TTFindReplaceDialog::OnClose)

    EVT_UPDATE_UI(ID_BUTTON_FIND, TTFindReplaceDialog::OnUpdateFindUI)
    //EVT_UPDATE_UI(ID_BUTTON_REPLACE, TTFindReplaceDialog::OnUpdateReplaceUI)
    //EVT_UPDATE_UI(ID_BUTTON_REPLACE_FIND, TTFindReplaceDialog::OnUpdateReplaceFindUI)
    EVT_UPDATE_UI(ID_BUTTON_REPLACE_ALL, TTFindReplaceDialog::OnUpdateReplaceUI)

    EVT_CLOSE(TTFindReplaceDialog::OnCloseWindow)	

EVT_SIZE( TTFindReplaceDialog::OnSize )

END_EVENT_TABLE()


// ----------------------------------------------------------------------------
// TTFindReplaceDialog
// ----------------------------------------------------------------------------
// 

//helper functions for prepending strings to comboboxes
void PrependStringToCombo(const wxString& strValue, wxComboBox *pCombo)
{ 
  wxCHECK_RET(pCombo, "Invalid combobox in PrependStringToCombo");
  int itemPos = pCombo->FindString(strValue, true);

  if(itemPos == 0) 
    return;

  if( itemPos == wxNOT_FOUND )
  {
    unsigned int itemsCount = pCombo->GetCount();
    if(itemsCount == REUSE_COUNT) {
      pCombo->Delete(itemsCount-1);
    } 
  }
  else
  {
    pCombo->Delete(itemPos);    
  }

  pCombo->Insert(strValue, 0);
  pCombo->SetSelection(0);
}

#ifdef UNUSED_IDE_LIB_CODE
void InitComboBoxStrings(const wxArrayString& arValues, wxComboBox* pCombo)
{
    wxCHECK_RET(pCombo, wxT("Invalid combobox in InitComboBoxStrings"));

    pCombo->Clear();

    for (size_t n = 0; n < arValues.GetCount(); n++)
        pCombo->Append(arValues[n]);

    if (pCombo->GetCount() > 0)
        pCombo->SetSelection(0);
}
#endif // UNUSED_IDE_LIB_CODE

void TTFindReplaceDialog::Init()
{
  m_comboFind = NULL;
  m_comboRepl = NULL;

  m_chkRegExp = NULL;
  m_chkWrapSearch = NULL;

  m_radioScope = NULL;

  m_sttInfo = NULL;
}

bool TTFindReplaceDialog::Create(wxWindow *parent,
                                        wxFindReplaceData *data,
                                        const wxString& title,
                                        bool bReplaceDialog,
                                        int style)
{
  if ( !wxDialog::Create(parent, wxID_ANY, title,
                         wxDefaultPosition, wxDefaultSize,
                         wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER
                         | style) )
  {
    return false;
  }

  SetData(data);//{ m_FindReplaceData = data; }

  wxCHECK_MSG( m_FindReplaceData, false,
               _T("can't create dialog without data") );

  CreateItems2(this);
  UpdateControls();
  ChangeFindStyle(style);
  EnableReplacePart(bReplaceDialog);

  Centre( wxBOTH );
  m_comboFind->SetFocus();
  
  SetWrap(true); // Set the wrap to true by default

  return true;
}

wxSizer *TTFindReplaceDialog::CreateItems2( wxWindow *parent, bool call_fit, bool set_sizer )
{
    wxBoxSizer *item0 = new wxBoxSizer( wxVERTICAL );

    wxFlexGridSizer *item1 = new wxFlexGridSizer( 3, 0, 0 );
    item1->AddGrowableCol( 2);

    wxStaticText *item2 = new wxStaticText( parent, ID_TEXT_FIND, wxT("Find:"), wxDefaultPosition, wxSize(80,-1), 0 );
    item1->Add( item2, 0, +wxALIGN_CENTER|wxALL, 5 );

    item1->Add( 10, 0, 0, +wxALIGN_CENTER|wxALL, 5 );
    
    wxComboBox *item3 = new wxComboBox( parent, ID_COMBO_FIND, wxT(""), wxDefaultPosition, wxDefaultSize, 0, NULL, wxCB_DROPDOWN );
    item1->Add( item3, 0, +wxEXPAND|wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticText *item4 = new wxStaticText( parent, ID_TEXT_REPLACE, wxT("Replace with:"), wxDefaultPosition, wxDefaultSize, 0 );
    item1->Add( item4, 0, +wxEXPAND|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item1->Add( 10, 0, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxComboBox *item5 = new wxComboBox( parent, ID_COMBO_REPLACE, wxT(""), wxDefaultPosition, wxSize(-1,-1), 0, NULL, wxCB_DROPDOWN );
    item1->Add( item5, 0, +wxGROW |wxALIGN_CENTER|wxALL, 5 );

    item0->Add( item1, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxFlexGridSizer *item6 = new wxFlexGridSizer( 2, 0, 0 );
    item6->AddGrowableCol( 0 );
    item6->AddGrowableCol( 1 );

    wxString strs7[] = 
    {
        wxT("Forward"), 
        wxT("Backward")
    };
    wxRadioBox *item7 = new wxRadioBox( parent, ID_RADIOBOX_DIRECTION, wxT("Direction"), wxDefaultPosition, wxDefaultSize, 2, strs7, 1, wxRA_SPECIFY_COLS );
    item6->Add( item7, 0, +wxADJUST_MINSIZE|wxGROW|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    wxString strs8[] = 
    {
        wxT("Current File"), 
        wxT("Selected lines")
    };

    wxRadioBox *item8 = new wxRadioBox( parent, ID_RADIOBOX_SCOPE, wxT("Scope"), wxDefaultPosition, wxDefaultSize, 2, strs8, 1, wxRA_SPECIFY_COLS );
    item6->Add( item8, 0, +wxGROW|wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );

    item0->Add( item6, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxStaticBox *item10 = new wxStaticBox( parent, -1, wxT("Options") );
    wxStaticBoxSizer *item9 = new wxStaticBoxSizer( item10, wxVERTICAL );

    wxFlexGridSizer *item11 = new wxFlexGridSizer( 2, 0, 0 );

    wxCheckBox *item12 = new wxCheckBox( parent, ID_CHECKBOX_CASE, wxT("Case sensitive"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item12, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item13 = new wxCheckBox( parent, ID_CHECKBOX_WRAP, wxT("Wrap search"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item13, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item14 = new wxCheckBox( parent, ID_CHECKBOX_WHOLE, wxT("Whole word"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item14, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxCheckBox *item15 = new wxCheckBox( parent, ID_CHECKBOX_REGULAR, wxT("Regular expressions"), wxDefaultPosition, wxDefaultSize, 0 );
    item11->Add( item15, 0, +wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item9->Add( item11, 0, +wxALIGN_CENTER|wxALL, 5 );

    item0->Add( item9, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxFlexGridSizer *item16 = new wxFlexGridSizer( 2, 0, 0 );

    wxButton *item17 = new wxButton( parent, ID_BUTTON_FIND, wxT("Find"), wxDefaultPosition, wxDefaultSize, 0 );  
    item16->Add( item17, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    item17->SetDefault();
    
    wxButton *item18 = new wxButton( parent, ID_BUTTON_REPLACE_FIND, wxT("Replace/Find"), wxDefaultPosition, wxDefaultSize, 0 );
    item16->Add( item18, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item19 = new wxButton( parent, ID_BUTTON_REPLACE, wxT("Replace"), wxDefaultPosition, wxDefaultSize, 0 );
    item16->Add( item19, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxButton *item20 = new wxButton( parent, ID_BUTTON_REPLACE_ALL, wxT("Replace All"), wxDefaultPosition, wxDefaultSize, 0 );
    item16->Add( item20, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    item0->Add( item16, 0, +wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    wxFlexGridSizer *item21 = new wxFlexGridSizer( 3, 0, 0 );
    item21->AddGrowableCol( 2 );

    wxStaticText *item22 = new wxStaticText( parent, ID_TEXT_NOTIFICATION, wxT("            "), wxDefaultPosition, wxDefaultSize, 0 );
    item21->Add( item22, 0, +wxALIGN_CENTER|wxALL, 5 );

    item21->Add( 10, 0, 0, +wxALIGN_CENTER|wxALL, 5 );

    wxButton *item23 = new wxButton( parent, ID_BUTTON_CLOSE, wxT("Close"), wxDefaultPosition, wxDefaultSize, 0 );
    item21->Add( item23, 0, +wxALIGN_RIGHT|wxALIGN_CENTER_VERTICAL|wxALL, 5 );
    SetEscapeId(ID_BUTTON_CLOSE);

    item0->Add( item21, 0, +wxGROW|wxALIGN_CENTER_VERTICAL|wxALL, 5 );

    if (set_sizer)
    {
        parent->SetSizer( item0 );
        if (call_fit)
            item0->SetSizeHints( parent );
    }

  m_comboFind = item3;
  m_comboRepl = item5;
  m_radioDir = item7;
  m_radioScope = item8;
  m_chkWord = item14;
  m_chkCase = item12;
  m_chkRegExp = item15;
  m_chkWrapSearch = item13;
  m_sttInfo = item22;

  m_sttReplace = item4;//"Replace with:" static text
  m_btbReplaceFind = item18;//"Replace/Find" button
  m_btbReplace = item19;//"Replace" button
  m_btbReplaceAll = item20;//"Replace All" button
    
  return item0;
}

void TTFindReplaceDialog::EnableReplacePart(bool bEnable)
{
  m_bReplaceDialog = bEnable;
  if ( m_bReplaceDialog && !HasFlag(wxFR_REPLACEDIALOG) ||
       !m_bReplaceDialog && HasFlag(wxFR_REPLACEDIALOG) )
    ToggleWindowStyle(wxFR_REPLACEDIALOG);

  m_sttReplace->Enable(bEnable);
  m_comboRepl->Enable(bEnable);
  m_btbReplaceFind->Enable(bEnable);
  m_btbReplace->Enable(bEnable);
  m_btbReplaceAll->Enable(bEnable);

  //SetTitle(m_bReplaceDialog ? "Find and Replace" : "Find");

  if(!m_bReplaceDialog) {
    m_comboRepl->SetValue("");
  }
  
}
void TTFindReplaceDialog::EnableReplaceButt(bool bEnable)
{
  m_btbReplace->Enable(bEnable);
  m_btbReplaceFind->Enable(bEnable);
}


void TTFindReplaceDialog::OnSize(wxSizeEvent &event)
{
  //wxSize sz= GetMinSize();

  event.Skip(true);
}

void TTFindReplaceDialog::UpdateControls(  )
{

  int flags = m_FindReplaceData->GetFlags();
    
  m_chkCase->SetValue(HAS_BIT(flags,wxFR_MATCHCASE));

  m_chkWord->SetValue(HAS_BIT(flags,wxFR_WHOLEWORD));

  m_radioDir->SetSelection( flags & wxFR_DOWN ? 0:1 );  

  m_chkWrapSearch->SetValue(HAS_BIT(flags,TT_FR_WRAP));

  m_chkRegExp->SetValue(HAS_BIT(flags,TT_FR_REGEXP));
    
}

void TTFindReplaceDialog::ChangeFindStyle(int style)
{ 
  m_FindStyle = style;
  m_chkCase->Enable(!HAS_BIT(style, wxFR_NOMATCHCASE));
  
  m_chkWord->Enable(!HAS_BIT(style, wxFR_NOWHOLEWORD));
  
  m_radioDir->Enable(!HAS_BIT(style, wxFR_NOUPDOWN));

  m_chkWrapSearch->Enable(!HAS_BIT(style, TT_FR_NOWRAP));
  
  m_chkRegExp->Enable(!HAS_BIT(style, TT_FR_NOREGEXP));

  m_radioScope->Enable(!HAS_BIT(style, TT_FR_NOSELECTEDLINES));

  if ( style & TT_FR_NOSELECTEDLINES )
  {
    m_radioScope->SetSelection(0);
  }
      
}

void TTFindReplaceDialog::SetFocusOnFind( )
{
  m_comboFind->SetFocus();
}

void TTFindReplaceDialog::InitFindField( wxString strValue)
{
  m_comboFind->SetValue(strValue);
}

void TTFindReplaceDialog::SetScope(Scope scope)
{
  int style = m_FindStyle; 
  if(scope == selected_lines && (style & TT_FR_NOSELECTEDLINES))
  {
    return;
  }

  m_radioScope->SetSelection(scope);
}

void TTFindReplaceDialog::SetDirection(Direction dir)
{
  int style = m_FindStyle; 
  if(dir == backward && (style & TT_FR_NOUPDOWN))
  {
    return;
  }

  m_radioDir->SetSelection(dir);
}

void TTFindReplaceDialog::SetWrap(bool bWrap)
{
  int style = m_FindStyle; 
  if(style & TT_FR_NOWRAP)
  {
    return;
  }

  m_chkWrapSearch->SetValue(bWrap);
}

void TTFindReplaceDialog::SetInfoString(const wxString& info)
{
  m_sttInfo->SetLabel(info);
  m_sttInfo->Wrap(200);
}

// ----------------------------------------------------------------------------
// send the notification event
// ----------------------------------------------------------------------------

void TTFindReplaceDialog::SendEvent(const wxEventType& evtType)
{
    wxFindDialogEvent event(evtType, GetId());
    event.SetEventObject(this);

    wxString strFindValue = m_comboFind->GetValue();

    event.SetFindString(strFindValue);
    if ( HasFlag(wxFR_REPLACEDIALOG) )
    {
        event.SetReplaceString(m_comboRepl->GetValue());
    }

    int flags = GetFindFlags();
    
    event.SetFlags(flags);

    Send(event);
}

int TTFindReplaceDialog::GetFindFlags()
{
    int flags = 0;

    if (m_chkCase->GetValue())   
    flags |= wxFR_MATCHCASE;

    if (m_chkWord->GetValue())   
    flags |= wxFR_WHOLEWORD;

    if ( !m_radioDir || m_radioDir->GetSelection() == 0 )
    {
        flags |= wxFR_DOWN;
    }

    
    if (m_chkRegExp->GetValue())  
    flags |= TT_FR_REGEXP;

    if (m_chkWrapSearch->GetValue())  
    flags |= TT_FR_WRAP;
    

    if (m_radioScope->GetSelection()==1)            
    flags |= TT_FR_SELECTEDLINES;

  return flags;
}

// ----------------------------------------------------------------------------
// event handlers
// ----------------------------------------------------------------------------

void TTFindReplaceDialog::OnFind(wxCommandEvent& WXUNUSED(event))
{
  SetInfoString("");
  wxString strComboValue = m_comboFind->GetValue();
  PrependStringToCombo(strComboValue, m_comboFind);

  SendEvent(wxEVT_COMMAND_FIND_NEXT);
}

void TTFindReplaceDialog::OnReplace(wxCommandEvent& WXUNUSED(event))
{
  SetInfoString("");
  wxString strComboValue = m_comboRepl->GetValue();
  PrependStringToCombo(strComboValue, m_comboRepl);

  SendEvent(wxEVT_COMMAND_FIND_REPLACE);
}

void TTFindReplaceDialog::OnReplaceFind(wxCommandEvent& WXUNUSED(event))
{
  SetInfoString("");

  wxString strComboValue = m_comboFind->GetValue();
  PrependStringToCombo(strComboValue, m_comboFind);
  strComboValue = m_comboRepl->GetValue();
  PrependStringToCombo(strComboValue, m_comboRepl);


  SendEvent(wxEVT_COMMAND_FIND_REPLACE_FIND);
}

void TTFindReplaceDialog::OnReplaceAll(wxCommandEvent& WXUNUSED(event))
{
  SetInfoString("");

  wxString strComboValue = m_comboFind->GetValue();
  PrependStringToCombo(strComboValue, m_comboFind);
  strComboValue = m_comboRepl->GetValue();
  PrependStringToCombo(strComboValue, m_comboRepl);

  SendEvent(wxEVT_COMMAND_FIND_REPLACE_ALL);
}

void TTFindReplaceDialog::OnClose(wxCommandEvent& WXUNUSED(event))
{
  SendEvent(wxEVT_COMMAND_FIND_CLOSE);
}

void TTFindReplaceDialog::OnCloseWindow(wxCloseEvent &)
{
  SendEvent(wxEVT_COMMAND_FIND_CLOSE);
}

void TTFindReplaceDialog::OnUpdateFindUI(wxUpdateUIEvent &event)
{
  // we can't search for empty strings
  wxString strFindValue = m_comboFind->GetValue();
  event.Enable( !strFindValue.empty() );
}

void TTFindReplaceDialog::OnUpdateReplaceUI(wxUpdateUIEvent &event)
{
  // we can't replace for empty strings
  wxString strFindValue = m_comboFind->GetValue();
  event.Enable( HasFlag(wxFR_REPLACEDIALOG) && !strFindValue.empty() );
}

#ifdef UNUSED_IDE_LIB_CODE
void TTFindReplaceDialog::OnUpdateReplaceFindUI(wxUpdateUIEvent &event)
{
  //event.Enable(false);
  wxString strFindValue = m_comboFind->GetValue();
  event.Enable( HasFlag(wxFR_REPLACEDIALOG) && !strFindValue.empty() );
}
#endif // UNUSED_IDE_LIB_CODE



void TTFindReplaceDialog::Send(wxFindDialogEvent& event)
{
    // we copy the data to dialog->GetData() as well

  if ( HasFlag(wxFR_REPLACEDIALOG) && 
       event.GetEventType() == wxEVT_COMMAND_FIND_REPLACE_FIND )
  {
      m_FindReplaceData->SetReplaceString(event.GetReplaceString());
  }

  wxFindReplaceDialogBase::Send(event);

}

void TTFindReplaceDialog::FindNext()
{
  SendEvent(wxEVT_COMMAND_FIND_NEXT);
}

void TTFindReplaceDialog::FindPrev()
{
    const wxEventType& evtType = wxEVT_COMMAND_FIND_NEXT;
    wxFindDialogEvent event(evtType, GetId());
    event.SetEventObject(this);

    wxString strFindValue = m_comboFind->GetValue();

    event.SetFindString(strFindValue);
    if ( HasFlag(wxFR_REPLACEDIALOG) )
    {
        event.SetReplaceString(m_comboRepl->GetValue());
    }

    int flags = GetFindFlags();

    int style = m_FindStyle; 
    if((style & TT_FR_NOUPDOWN) == 0){
        int dir = m_radioDir->GetSelection();
        if(dir == forward) {
            flags = flags & (~wxFR_DOWN);
        }else
            if(dir == backward) {
                flags |= wxFR_DOWN;
            }

    }
    
    event.SetFlags(flags);

    Send(event);
}

#endif // wxUSE_FINDREPLDLG
