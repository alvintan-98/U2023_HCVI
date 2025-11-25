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

#ifndef _QAF_OUTPUT_TEXT_CTRL_H
#define _QAF_OUTPUT_TEXT_CTRL_H

//----------------------------------------------------------------------------
// headers
//----------------------------------------------------------------------------
#include <wx/wx.h>
#include <wx/textctrl.h>

//----------------------------------------------------------------------------
// implementation
//----------------------------------------------------------------------------
class CSCQAFOutputTextCtrl: public wxTextCtrl
{
public:
	CSCQAFOutputTextCtrl(wxWindow* parent, wxWindowID id, const wxString& value="", 
		const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize,
		long style = 0, const wxValidator& validator = wxDefaultValidator,
		const wxString& name = wxTextCtrlNameStr);

private:
	// Event Handlers
	void OnMouseEvent(wxMouseEvent& event);
	void onClear(wxCommandEvent& WXUNUSED(event));
	void onSave(wxCommandEvent& WXUNUSED(event));

    DECLARE_EVENT_TABLE()
};

#endif // _QAF_OUTPUT_TEXT_CTRL_H

