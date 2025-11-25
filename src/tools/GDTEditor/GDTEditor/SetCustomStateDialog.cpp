#include "SetCustomStateDialog.h"

#include "wx/sizer.h"
#include "wx/button.h"
#include "wx/textctrl.h"
#include "wx/valtext.h"
#include "wx/stattext.h"
#include "wx/grid.h"

SetCustomStateDialog::SetCustomStateDialog( wxWindow *a_pParent, wxWindowID a_ID,
										    const wxString &a_strTitle,
											int a_iCustomStatesCount,
											const wxPoint &a_Pos,
											const wxSize &a_Size,
											signed int a_lStyle,
											const wxString &a_strName )
: wxDialog( a_pParent, a_ID, a_strTitle, a_Pos, a_Size, a_lStyle, a_strName )
, m_pOkButton( GDT_NULL )
, m_pCancelButton( GDT_NULL )
, m_pStaticText( GDT_NULL )
, m_pTextCtrl( GDT_NULL )
, m_iCustomStatesCount( a_iCustomStatesCount )
, m_iCurrCustomState( -1 )
{
	try
	{
		// Create sizers to show controls in dialog.
		wxBoxSizer *pBoxSizer = new wxBoxSizer( wxVERTICAL | wxVERTICAL );

		// Create grid sizer for buttons.
		wxGridSizer *pGridSizer = new wxGridSizer( 1, 2, 0, 0 );

		// Create static text.
		wxString strLabel = wxString::Format( _("Please enter number from 0 to %d."), m_iCustomStatesCount - 1 );
		m_pStaticText = new wxStaticText( this, wxID_ANY, strLabel );
		pBoxSizer->Add( m_pStaticText, 1, +wxGROW | wxALL, 5 );

		// Create text control.
		m_pTextCtrl = new wxTextCtrl( this, wxID_ANY );
		// Set validator on text control.
		wxTextValidator textValidator( wxFILTER_NUMERIC );
		m_pTextCtrl->SetValidator( textValidator );
		pBoxSizer->Add( m_pTextCtrl, 1, +wxGROW | wxLEFT | wxRIGHT, 5 );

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

	Connect( wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SetCustomStateDialog::OnOkButtonClicked ) );
}

SetCustomStateDialog::~SetCustomStateDialog()
{
	Disconnect( wxID_OK, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( SetCustomStateDialog::OnOkButtonClicked ) );

	delete m_pOkButton;
	delete m_pCancelButton;
	delete m_pStaticText;
	delete m_pTextCtrl;
}

// Set current custom state.
void
SetCustomStateDialog::SetCurrentCustomState( int a_iCurrCustomState )
{
	m_iCurrCustomState = a_iCurrCustomState;
	if( (m_iCurrCustomState < 0) || (m_iCurrCustomState >= m_iCustomStatesCount) )
		m_iCurrCustomState = 0;

	// Set custom state in text control.
	if( m_pTextCtrl )
		m_pTextCtrl->SetValue( wxString::Format( _("%d"), m_iCurrCustomState ) );
}

// Returns current state.
int
SetCustomStateDialog::GetCurrentCustomState()
{
	// Get data from text control.
	if( m_pTextCtrl )
	{
		wxString strState = m_pTextCtrl->GetValue();
		long lState;
		if( strState.ToLong( &lState ) )
		{
			m_iCurrCustomState = (int)lState;
			return m_iCurrCustomState;
		}
	}

	return -1;
}

// Function to process Ok button clicked event.
void
SetCustomStateDialog::OnOkButtonClicked( wxCommandEvent &a_Event )
{
	// Get data from text control.
	if( m_pTextCtrl )
	{
		wxString strState = m_pTextCtrl->GetValue();
		long lState;
		bool bIsNumber = strState.ToLong( &lState );
		if( !bIsNumber || (lState < 0) || (lState >= m_iCustomStatesCount) )
		{
			wxMessageBox( wxString::Format( _("Wrong value: Please enter number from 0 to %d."), m_iCustomStatesCount - 1 ) );
			return;
		}
	}

	a_Event.Skip();
}
