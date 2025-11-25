//**************************************************************
//

//--------------------------------------------------------------
//
//  Copyright(c) Credence Systems Inc., 2007
//
//  Version:    1.0
//
//  Date:       02/05/07
//
//  Author:     Hong Lin
//
//  Description:    log text ctrl 
//
//--------------------------------------------------------------

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include "CSCQAFOutputTextCtrl.h"

//----------------------------------------------------------------------------
// declarations
//----------------------------------------------------------------------------

enum {
  ID_QUICKMENU_OUTPUT_CLEAR = 18000,
  ID_QUICKMENU_OUTPUT_SAVE
};

//----------------------------------------------------------------------------
// implementation 
//---------------------------------------------------------------------------
BEGIN_EVENT_TABLE (CSCQAFOutputTextCtrl, wxTextCtrl)
	EVT_MOUSE_EVENTS(CSCQAFOutputTextCtrl::OnMouseEvent)
	EVT_MENU(ID_QUICKMENU_OUTPUT_CLEAR, CSCQAFOutputTextCtrl::onClear)
	EVT_MENU(ID_QUICKMENU_OUTPUT_SAVE, CSCQAFOutputTextCtrl::onSave)
END_EVENT_TABLE()

//----------------------------------------------------------------------------

CSCQAFOutputTextCtrl::CSCQAFOutputTextCtrl(wxWindow* parent, wxWindowID id, 
		const wxString& value, const wxPoint& pos,
		const wxSize& size, long style, const wxValidator& validator, 
		const wxString& name) :
  wxTextCtrl(parent, id, value, pos, size, style, validator, name)
{
  // O.K. Let WxWidgets create the window
}

void CSCQAFOutputTextCtrl::OnMouseEvent(wxMouseEvent& event)
{
	wxPoint clickPoint = event.GetPosition();
	if (event.RightDown()) {
		wxMenu* actionMenu = new wxMenu(wxEmptyString);
		actionMenu->Append(ID_QUICKMENU_OUTPUT_CLEAR, "Clear Text");
		actionMenu->Append(ID_QUICKMENU_OUTPUT_SAVE, "Save to File");
		wxPoint menuPoint  = clickPoint;
		PopupMenu(actionMenu, menuPoint);
	} else {
		event.Skip();
		SetFocus();
	}
}

void CSCQAFOutputTextCtrl::onClear(wxCommandEvent& WXUNUSED(event))
{
	Clear();
}

void CSCQAFOutputTextCtrl::onSave(wxCommandEvent& WXUNUSED(event))
{
	wxFileDialog saveDialog(this, "Save QAF Output Contents", "", "", "*.txt",
				wxSAVE | wxOVERWRITE_PROMPT);

	if (saveDialog.ShowModal() == wxID_OK)
	{
		SaveFile(saveDialog.GetPath());
	}
}


