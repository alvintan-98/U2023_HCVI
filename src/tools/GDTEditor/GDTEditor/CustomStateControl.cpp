#include "CustomStateControl.h"
#include "WorkingAreaWindow.h"

#include "ToolBar_icons/Decrement_State.xpm"
#include "ToolBar_icons/Increment_State.xpm"

#define SUB_CONTROLS_HEIGHT			16
#define SUB_BUTTON_WIDTH			16
#define SUB_CONTROLS_SEPARATOR		2
#define SUB_STATES_AREA_WIDTH		80

#define STATE_HEADER				_("State")
#define STATE_SEPARATOR				' '

CustomStateControl::CustomStateControl( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID, wxDefaultPosition, wxDefaultSize, wxBORDER_NONE )
, m_pWorkingArea( GDT_NULL )
, m_iCustomStatesCount( 0 )
, m_iCurrCustomState( -1 )
, m_pDecrCustomStateButton( GDT_NULL )
, m_pIncrCustomStateButton( GDT_NULL )
, m_pCustomStatesComboBox( GDT_NULL )
{
	// Initialize control size and sub controls.
	InitControl();

	Connect( ID_DECREMENT_CUSTOM_STATE, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomStateControl::OnStateDecremented ) );
	Connect( ID_STATES_AREA, wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( CustomStateControl::OnStateChanged ) );
	Connect( ID_INCREMENT_CUSTOM_STATE, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomStateControl::OnStateIncremented ) );
}

CustomStateControl::~CustomStateControl()
{
	Disconnect( ID_DECREMENT_CUSTOM_STATE, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomStateControl::OnStateDecremented ) );
	Disconnect( ID_STATES_AREA, wxEVT_COMMAND_TEXT_UPDATED, wxCommandEventHandler( CustomStateControl::OnStateChanged ) );
	Disconnect( ID_INCREMENT_CUSTOM_STATE, wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( CustomStateControl::OnStateIncremented ) );

	delete m_pDecrCustomStateButton;
	delete m_pIncrCustomStateButton;
	delete m_pCustomStatesComboBox;
}

// Set working area.
void
CustomStateControl::SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;
}

// Set custom states count.
void
CustomStateControl::SetCustomStatesCount( int a_iCustomStatesCount )
{
	if( !m_pCustomStatesComboBox )
		return;

	m_iCustomStatesCount = a_iCustomStatesCount;

	// Update combo box.
	m_pCustomStatesComboBox->Clear();

	// Add new states.
	for( int i = 0; i < m_iCustomStatesCount; ++i )
	{
		wxString strState = STATE_HEADER;
		strState += STATE_SEPARATOR;
		strState += wxString::Format( _("%d"), i );
		m_pCustomStatesComboBox->Insert( strState, i );
	}
}

// Set current custom state.
void
CustomStateControl::SetCurrentCustomState( int a_iCurrCustomState )
{
	if( !m_pDecrCustomStateButton || !m_pCustomStatesComboBox || !m_pIncrCustomStateButton )
		return;

	if( (a_iCurrCustomState < 0) || (a_iCurrCustomState >= m_iCustomStatesCount) )
		return;

	m_iCurrCustomState = a_iCurrCustomState;

	// Update combo box.
	wxString strState = STATE_HEADER;
	strState += STATE_SEPARATOR;
	strState += wxString::Format( _("%d"), m_iCurrCustomState );
	m_pCustomStatesComboBox->SetValue( strState );

	// Update buttons.
	m_pDecrCustomStateButton->Enable( true );
	m_pIncrCustomStateButton->Enable( true );

	if( m_iCurrCustomState == 0 )
		m_pDecrCustomStateButton->Enable( false );
	if( m_iCurrCustomState == (m_iCustomStatesCount - 1) )
		m_pIncrCustomStateButton->Enable( false );
}

// Initialize control size and sub controls.
void
CustomStateControl::InitControl()
{
	// Set control size.
	SetSize( (SUB_BUTTON_WIDTH * 2) + (SUB_CONTROLS_SEPARATOR * 4) + SUB_STATES_AREA_WIDTH,
			 SUB_CONTROLS_HEIGHT + (SUB_CONTROLS_SEPARATOR * 3) );

	try
	{
		// Create decrement button.
		wxBitmap decrBitmap( Decrement_State_xpm );
		m_pDecrCustomStateButton = new wxBitmapButton( this, ID_DECREMENT_CUSTOM_STATE, decrBitmap,
													   wxPoint( SUB_CONTROLS_SEPARATOR, SUB_CONTROLS_SEPARATOR * 2 ),
													   wxSize( SUB_BUTTON_WIDTH, SUB_CONTROLS_HEIGHT ) );
		m_pDecrCustomStateButton->Enable( false );

		// Create statuses combo box.
		m_pCustomStatesComboBox = new wxComboBox( this, ID_STATES_AREA, GDT_EMPTY_WX_STRING,
												  wxPoint( (SUB_CONTROLS_SEPARATOR * 2) +
														   SUB_BUTTON_WIDTH,
														   SUB_CONTROLS_SEPARATOR ),
												  wxSize( SUB_STATES_AREA_WIDTH,
														  SUB_CONTROLS_HEIGHT ),
												  0, GDT_NULL, wxCB_READONLY );

		// Create increment button.
		wxBitmap incrBitmap( Increment_State_xpm );
		m_pIncrCustomStateButton = new wxBitmapButton( this, ID_INCREMENT_CUSTOM_STATE, incrBitmap,
													   wxPoint( (SUB_CONTROLS_SEPARATOR * 3) + SUB_BUTTON_WIDTH +
																SUB_STATES_AREA_WIDTH, SUB_CONTROLS_SEPARATOR * 2 ),
													   wxSize( SUB_BUTTON_WIDTH, SUB_CONTROLS_HEIGHT ) );
		m_pIncrCustomStateButton->Enable( false );
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Functions to process events from sub controls.
void
CustomStateControl::OnStateDecremented( wxCommandEvent &a_Event )
{
	if( m_iCurrCustomState <= 0 )
		return;

	// Decrement custom state.
	--m_iCurrCustomState;
	SetCurrentCustomState( m_iCurrCustomState );

	// Set current custom state in working area.
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateChanged( m_iCurrCustomState, true );
}

void
CustomStateControl::OnStateChanged( wxCommandEvent &a_Event )
{
	if( !m_pCustomStatesComboBox )
		return;

	// Get custom state from combo box.
	m_iCurrCustomState = m_pCustomStatesComboBox->GetSelection();
	if( m_iCurrCustomState == wxNOT_FOUND )
		m_iCurrCustomState = 0;

	SetCurrentCustomState( m_iCurrCustomState );

	// Set current custom state in working area.
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateChanged( m_iCurrCustomState, true );
}

void
CustomStateControl::OnStateIncremented( wxCommandEvent &a_Event )
{
	if( m_iCurrCustomState >= (m_iCustomStatesCount - 1) )
		return;

	// Increment custom state.
	++m_iCurrCustomState;
	SetCurrentCustomState( m_iCurrCustomState );

	// Set current custom state in working area.
	if( m_pWorkingArea )
		m_pWorkingArea->CustomStateChanged( m_iCurrCustomState, true );
}
