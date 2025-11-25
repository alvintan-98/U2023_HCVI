#include "CustomObjectSaveDialog.h"
#include "GDTEditingEngine.h"

#include "wx/sizer.h"
#include "wx/button.h"
#include "wx/radiobox.h"
#include "wx/textctrl.h"
#include "wx/stattext.h"
#include "wx/grid.h"

CustomObjectSaveDialog::CustomObjectSaveDialog( wxWindow *a_pParent, wxWindowID a_ID,
											    const wxString &a_strTitle,
												GDTEditor::GDTEditingEngine *a_pGDTEditingEngine,
												const wxPoint &a_Pos,
												const wxSize &a_Size,
												signed int a_lStyle,
												const wxString &a_strName )
: wxDialog( a_pParent, a_ID, a_strTitle, a_Pos, a_Size, a_lStyle, a_strName )
, m_pOkButton( GDT_NULL )
, m_pCancelButton( GDT_NULL )
, m_pSaveLocation( GDT_NULL )
, m_pStTextObjectName( GDT_NULL )
, m_pTextCtrlObjectName( GDT_NULL )
, m_pGDTEditingEngine( a_pGDTEditingEngine )
, m_strGlobalLibraryFilePath( "" )
{
	try
	{
		// Create sizers to show controls in dialog.
		wxBoxSizer *pBoxSizer = new wxBoxSizer( wxVERTICAL | wxVERTICAL );

		// Create grid sizer for buttons.
		wxGridSizer *pGridSizer = new wxGridSizer( 1, 3, 0, 0 );

		// Create radio box.
		wxString strListOfLocations[2];
		strListOfLocations[0] = _("Global");
		strListOfLocations[1] = _("Local");
		m_pSaveLocation = new wxRadioBox( this, wxID_ANY, _("Save location"),
										  wxDefaultPosition, wxDefaultSize,
										  2, strListOfLocations );
		pBoxSizer->Add( m_pSaveLocation, 0, +wxGROW | wxALL, 5 );

		// Create static text.
		m_pStTextObjectName = new wxStaticText( this, wxID_ANY, _("Custom object name:") );
		pBoxSizer->Add( m_pStTextObjectName, 1, +wxGROW | wxALL, 5 );

		// Create text control.
		m_pTextCtrlObjectName = new wxTextCtrl( this, wxID_ANY );
		pBoxSizer->Add( m_pTextCtrlObjectName, 1, +wxGROW | wxLEFT | wxRIGHT, 5 );
		m_pTextCtrlObjectName->SetFocus();

		// Create buttons.
		m_pOkButton = new wxButton( this, wxID_OK, _("OK") );
		m_pOkButton->SetDefault();
		pGridSizer->Add( m_pOkButton );
		m_pCancelButton = new wxButton( this, wxID_CANCEL, _("Cancel") );
		pGridSizer->Add( m_pCancelButton );

		pBoxSizer->Add( pGridSizer, 0, +wxGROW | wxALL, 10 );

		SetSizer( pBoxSizer );
		pBoxSizer->SetSizeHints( this );
	}
	catch( std::bad_alloc const& )
	{
	}

	Connect( wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomObjectSaveDialog::OnOkButtonClicked ) );
}

CustomObjectSaveDialog::~CustomObjectSaveDialog()
{
	Disconnect( wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomObjectSaveDialog::OnOkButtonClicked ) );

	delete m_pOkButton;
	delete m_pCancelButton;
	delete m_pSaveLocation;
	delete m_pStTextObjectName;
	delete m_pTextCtrlObjectName;
}

// Set and get custom object name.
void
CustomObjectSaveDialog::SetCustomObjectName( const std::string &a_strCustObjName )
{
	// Set custom state in text control.
	if( m_pTextCtrlObjectName )
	{
		m_pTextCtrlObjectName->SetValue( GDTEditor::g_stdStr2wxStr( a_strCustObjName ) );
		m_pTextCtrlObjectName->SelectAll();
	}
}

std::string
CustomObjectSaveDialog::GetCustomObjectName() const
{
	if( m_pTextCtrlObjectName )
		return GDTEditor::g_wxStr2stdStr( m_pTextCtrlObjectName->GetValue() );

	return "";
}

// Set and get custom object save location.
void
CustomObjectSaveDialog::SetCustomObjectSaveLocation( bool a_bCustObjSaveLocation )
{
	if( !m_pSaveLocation )
		return;

	m_pSaveLocation->SetSelection( (a_bCustObjSaveLocation ? 0 : 1) );
}

bool
CustomObjectSaveDialog::GetCustomObjectSaveLocation() const
{
	if( !m_pSaveLocation )
		return false;

	return ((m_pSaveLocation->GetSelection() == 0) ? true : false);
}

// Set global library file path.
void
CustomObjectSaveDialog::SetGlobalLibraryFilePath( const std::string &a_strGlobalLibraryFilePath )
{
	m_strGlobalLibraryFilePath = a_strGlobalLibraryFilePath;
}

// Function to process Ok button clicked event.
void
CustomObjectSaveDialog::OnOkButtonClicked( wxCommandEvent &a_Event )
{
	// Get data from text control.
	if( m_pTextCtrlObjectName && m_pGDTEditingEngine )
	{
		// Check permission for global library.
		if( m_pSaveLocation->GetSelection() == 0 )
		{
			if( !GDTEditor::g_isFileWritable( m_strGlobalLibraryFilePath ) )
			{
				wxMessageBox( _(Err_Permission_For_Global_Library) );
				return;
			}
		}

		wxString strObjName = m_pTextCtrlObjectName->GetValue();
		std::string strObjNameWithPrefix = GDTEditor::g_wxStr2stdStr( strObjName );
		strObjNameWithPrefix = (GetCustomObjectSaveLocation() ? GLOBAL_LIB_PREFIX : LOCAL_LIB_PREFIX) + strObjNameWithPrefix;
		std::string strErrorMessage;
		// Convert object name to standard string and check if it is correct.
		if( !(m_pGDTEditingEngine->isCustomObjectNameCorrect( GDTEditor::g_wxStr2stdStr( strObjName ), strErrorMessage )) )
		{
			wxMessageBox( GDTEditor::g_stdStr2wxStr( strErrorMessage ) );
			return;
		}

		// Check if object name is already exists or not.
		if( m_pGDTEditingEngine->isCustomObjectNameExists( strObjNameWithPrefix ) )
		{
			// Show message dialog to ask about deleting.
			wxString strMessage = _("The object ");
			strMessage += strObjName;
			strMessage += _(" already exists.\nDo you want to overwrite it?");
			wxMessageDialog msgDialog( GDT_NULL, strMessage, _("Custom object already exists"), wxYES_NO );
			if( msgDialog.ShowModal() != wxID_YES )
				return;
		}
	}

	a_Event.Skip();
}
