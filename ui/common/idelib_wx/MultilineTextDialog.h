/////////////////////////////////////////////////////////////////////////////
// Name:        filebrws.h
// Author:      John Labenski
// Created:     07/01/02
// Copyright:   John Labenski, 2002
// License:     wxWidgets
/////////////////////////////////////////////////////////////////////////////
 
#ifndef MULTILINETEXTDIALOG_H
#define  MULTILINETEXTDIALOG_H 

//----------------------------------------------------------------------------
// MultilineTextDialog : wxTextEntryDialog for multiple lines  
//----------------------------------------------------------------------------
#include "wx/textdlg.h"
#ifdef UNUSED_IDE_LIB_CODE

class MultilineTextDialog : public wxTextEntryDialog
{
public:
    MultilineTextDialog(wxWindow *parent,
                        const wxString& message,
                        const wxString& caption = wxGetTextFromUserPromptStr,
                        const wxString& value = wxEmptyString,
                        long  style = 0,
                        const wxPoint& pos = wxDefaultPosition);
};
#endif // UNUSED_IDE_LIB_CODE


// support dialog for the global result
class LtxMultilineTextDialog : public wxDialog
{
  DECLARE_CLASS(LtxMultilineTextDialog)
  DECLARE_EVENT_TABLE()

protected:
  wxTextCtrl   * m_textCtrl; 
  
public:
  LtxMultilineTextDialog(wxWindow * parent, int window_id, const wxString& message, 
                         const wxString& caption, wxString& value, 
                         int window_style = wxDEFAULT_DIALOG_STYLE, 
                         int buttonStyle = wxOK|wxCANCEL, bool readOnly = false, const wxSize& size = wxDefaultSize);
  virtual ~LtxMultilineTextDialog() {}

  wxString GetTextString() {return m_textCtrl->GetValue();}
};

#endif // MULTILINETEXTDIALOG_H  

