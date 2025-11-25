/////////////////////////////////////////////////////////////////////////////
// Name:        filebrws.cpp
// Author:      John Labenski
// Created:     07/01/02
// Copyright:   John Labenski, 2002
// License:     wxWidgets
/////////////////////////////////////////////////////////////////////////////
 
#ifndef MULTILINETEXTDIALOG_H
#include "MultilineTextDialog.h"
#endif
#ifndef __WX__SIZERPROD__
#include "guibuilder.h"  
#endif

#ifdef UNUSED_IDE_LIB_CODE
//------------------------------------------------------------------------------
// MultilineTextDialog - makes the wxTextEntryDialog multiline .cpp
//------------------------------------------------------------------------------
 
MultilineTextDialog::MultilineTextDialog(wxWindow *parent,
                                         const wxString& message,
                                         const wxString& caption,
                                         const wxString& value,
                                         long style,
                                         const wxPoint& pos)
                    : wxTextEntryDialog(parent,
					message, 
					caption, 
					value,
					style|wxTextEntryDialogStyle|wxTE_MULTILINE,
					pos)
{
    int height = m_textctrl->GetSize().y;
    m_textctrl->SetSize(300, 100);
    height = (100-height > 0) ? 100 - height : 0;
    wxSize size(GetSize());
    SetSize(size.x, size.y+height);
    Layout();
    //m_textctrl->SetEditable(false);
}


/*
 Usage :

    MultilineTextDialog tDialog( this,
                                 wxT("Delete files(s)/dir(s)?"),
                                 wxT("Confirm deleting?"),
                                 fileNameString,
                                 wxTE_READONLY);

    if (tDialog.ShowModal() != wxID_OK)
        return false;
*/

#endif // UNUSED_IDE_LIB_CODE

//------------------------------------------------------------------------------
// LtxMultilineTextDialog - makes working multiline .cpp
//------------------------------------------------------------------------------
 
///////////////////////////////////////////////////////////////////////////////////////////////////
// 
//                       L T X    M U L T I L I N E    T E X T   D I A L O G
// 
///////////////////////////////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////////////////////////
// 
//                       G L O B A L   R E S U L T   D I A L O G
// 
///////////////////////////////////////////////////////////////////////////////////////////////////

IMPLEMENT_CLASS ( LtxMultilineTextDialog, wxDialog )
  
BEGIN_EVENT_TABLE(LtxMultilineTextDialog, wxDialog )
END_EVENT_TABLE()

/// 
/// wxWindow * parent, 
/// int windowId, 
/// const wxString& message - optional message to show above the text
/// const wxString& caption - window title
/// wxString& value  - text to show in the text control
/// int windowStyle  - dialog's style flags
/// int buttonStyle  - if wxOK show ok button, if wxCANCEL show cancel button, if wxOK | wxCANCEL show both
/// bool readOnly    - if false then text control is editable, otherwise readonly
/// const wxSize& sessionSize - size to make the window
LtxMultilineTextDialog::LtxMultilineTextDialog(wxWindow * parent, int windowId, const wxString& message, const wxString& caption, wxString& value, 
                                               int windowStyle, int buttonStyle, bool readOnly, const wxSize& sessionSize)
: wxDialog(parent, windowId,caption, wxDefaultPosition, sessionSize, windowStyle),
m_textCtrl(NULL)
{
  // initialize the class 
  wxString gbfString = 	"V{ %w.2a";
  if(!message.IsEmpty())
  {
    gbfString += " H{ '";
    gbfString += message;
    gbfString += "'}+"
                 " <hdiv>+  ";
  }

  gbfString += "    H{ [====]+,1:textCtrl }>+,1"
              "    <hdiv>+"
              "    H{ [_CANCEL_][_OK_]}"
              " }+";

  wxGuiBuilder gbf(gbfString);
  gbf << wxGbTextCtrl(wxT("textCtrl"), &m_textCtrl);

  if( gbf.Build( this, wxID_ANY)) // build the guibuilder collection
  {
    SetSizer(gbf.GetSizer());

    wxButton * okbutton = (wxButton*)FindWindowById(wxID_OK, this);
    wxButton * cancelbutton = (wxButton*)FindWindowById(wxID_CANCEL, this);
    if(okbutton && (buttonStyle & wxOK)== 0)
    {
      okbutton->Show(false);
    }

    if(cancelbutton && (buttonStyle & wxCANCEL)== 0)
    {
      cancelbutton->Show(false);
    }

    m_textCtrl->SetValue(value);
    m_textCtrl->SetEditable(!readOnly);
  }
}


