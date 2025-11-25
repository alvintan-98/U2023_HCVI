#pragma once


#include "wx/dialog.h"

class wxButton;
class wxTextCtrl;
class wxStaticText;
class wxRadioBox;

namespace GDTEditor
{
	class GDTEditingEngine;
}

class CustomObjectSaveDialog : public wxDialog
{
public:
	// Constructor.
	CustomObjectSaveDialog( wxWindow *a_pParent, wxWindowID a_ID,
							const wxString &a_strTitle,
							GDTEditor::GDTEditingEngine *a_pGDTEditingEngine,
							const wxPoint &a_Pos = wxDefaultPosition,
							const wxSize &a_Size = wxDefaultSize,
							signed int a_lStyle = wxDEFAULT_DIALOG_STYLE,
							const wxString &a_strName = _("dialogBox") );

	// Destructor.
	~CustomObjectSaveDialog();

	// Set and get custom object name.
	void SetCustomObjectName( const std::string &a_strCustObjName );
	std::string GetCustomObjectName() const;

	// Set and get custom object save location.
	void SetCustomObjectSaveLocation( bool a_bCustObjSaveLocation );
	bool GetCustomObjectSaveLocation() const;

	// Set global library file path.
	void SetGlobalLibraryFilePath( const std::string &a_strGlobalLibraryFilePath );

private:
	// Function to process Ok button clicked event.
	void OnOkButtonClicked( wxCommandEvent &a_Event );

private:
	// Main controls and buttons.
	wxButton *m_pOkButton;
	wxButton *m_pCancelButton;
	wxRadioBox *m_pSaveLocation;
	wxStaticText *m_pStTextObjectName;
	wxTextCtrl *m_pTextCtrlObjectName;

	GDTEditor::GDTEditingEngine *m_pGDTEditingEngine;

	std::string m_strGlobalLibraryFilePath;
};
