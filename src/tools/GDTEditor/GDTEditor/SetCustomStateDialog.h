#pragma once

#include "GDTEditorDefinitions.h"

#include "wx/dialog.h"

class wxButton;
class wxTextCtrl;
class wxStaticText;

class SetCustomStateDialog : public wxDialog
{
public:
	//Constructor.
	SetCustomStateDialog( wxWindow *a_pParent, wxWindowID a_ID,
						  const wxString &a_strTitle,
						  int a_iCustomStatesCount,
						  const wxPoint &a_Pos = wxDefaultPosition,
						  const wxSize &a_Size = wxDefaultSize,
						  signed int a_lStyle = wxDEFAULT_DIALOG_STYLE,
						  const wxString &a_strName = _("dialogBox") );

	// Destructor.
	~SetCustomStateDialog();

	// Set current custom state.
	void SetCurrentCustomState( int a_iCurrCustomState );

	// Returns current custom state.
	int GetCurrentCustomState();

protected:
	// Function to process Ok button clicked event.
	void OnOkButtonClicked( wxCommandEvent &a_Event );

private:
	// Main controls, buttons and sizers.
	wxButton *m_pOkButton;
	wxButton *m_pCancelButton;
	wxStaticText *m_pStaticText;
	wxTextCtrl *m_pTextCtrl;

	// Custom states count.
	int m_iCustomStatesCount;

	// Current custom state.
	int m_iCurrCustomState;
};
