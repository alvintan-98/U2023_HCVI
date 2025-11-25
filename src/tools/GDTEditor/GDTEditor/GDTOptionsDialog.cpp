#include "GDTOptionsDialog.h"

#include "wx/sizer.h"
#include "wx/button.h"
#include "wx/grid.h"

#define GRID_COLUMN_SIZE				120
#define COLUMN_LABEL_SIZE				20
#define GRID_ROW_SIZE					20
#define GRID_ROW_LABEL_SIZE				200

// Constructor.
GDTOptionsDialog::GDTOptionsDialog( wxWindow *a_pParent, wxWindowID a_ID,
								    const wxString &a_strTitle,
									const wxPoint &a_Pos,
									const wxSize &a_Size,
									signed int a_lStyle,
									const wxString &a_strName )
: wxDialog( a_pParent, a_ID, a_strTitle, a_Pos, a_Size, a_lStyle, a_strName )
, m_pOptionsGrid( GDT_NULL )
, m_pOkButton( GDT_NULL )
, m_pCancelButton( GDT_NULL )
, m_pSetDefaultButton( GDT_NULL )
, m_uiGridSize( 0 )
, m_bSnapToGridChecker( false )
, m_bShowGridChecker( false )
, m_bIncludingSelectionChecker( false )
, m_Color( GDTEditor::default_color_index )
, m_LineStyle( GDTEditor::no_style )
, m_uiLineWidth( 0 )
, m_bFillingChecker( false )
, m_TextFont( GDTEditor::default_font )
, m_uiTextPoints( 0 )
, m_bShowStatesChoosingControl( false )
{
	try
	{
		// Create sizers to show controls in dialog.
		wxBoxSizer *pBoxSizer = new wxBoxSizer( wxVERTICAL | wxVERTICAL );

		// Create grid sizer for buttons.
		wxGridSizer *pGridSizer = new wxGridSizer( 1, 3, 0, 0 );

		// Create options grid.
		m_pOptionsGrid = new wxGrid( this, wxID_ANY/*, wxPoint( 0, 0 ), wxSize( 250, 100 )*/ );
		// Initialize options grid.
		InitializeOptionsGrid();

		pBoxSizer->Add( m_pOptionsGrid, 1, +wxGROW | wxALL, 10 );

		// Create buttons.
		m_pOkButton = new wxButton( this, wxID_OK, _("OK") );
		m_pOkButton->SetDefault();
		pGridSizer->Add( m_pOkButton );
		m_pCancelButton = new wxButton( this, wxID_CANCEL, _("Cancel") );
		pGridSizer->Add( m_pCancelButton );
		m_pSetDefaultButton = new wxButton( this, ID_SET_DEFAULT, _("Set Default") );
		pGridSizer->Add( m_pSetDefaultButton );

		pBoxSizer->Add( pGridSizer, 0, +wxGROW | wxALL, 10 );

		SetSizer( pBoxSizer );
		pBoxSizer->SetSizeHints( this );
	}
	catch( std::bad_alloc const& )
	{
	}

	Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( GDTOptionsDialog::OnButtonClicked ) );
}

// Destructor.
GDTOptionsDialog::~GDTOptionsDialog()
{
	Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( GDTOptionsDialog::OnButtonClicked ) );

	delete m_pOptionsGrid;
	delete m_pOkButton;
	delete m_pCancelButton;
	delete m_pSetDefaultButton;
}

// Set and get gird size.
void
GDTOptionsDialog::SetGridSize( unsigned int a_uiGridSize )
{
	if( !m_pOptionsGrid )
		return;

	m_uiGridSize = a_uiGridSize;
	wxString strCellValue = wxString::Format( _("%d"), m_uiGridSize );
	m_pOptionsGrid->SetCellValue( option_grid_size, 0, strCellValue );
}

unsigned int
GDTOptionsDialog::GetGridSize()
{
	m_uiGridSize = ConvertToUI( option_grid_size, m_uiGridSize );

	return m_uiGridSize;
}

// Set and get snap to grid checker.
void
GDTOptionsDialog::SetSnapToGridChecker( bool a_bSnapToGridChecker )
{
	if( !m_pOptionsGrid )
		return;

	m_bSnapToGridChecker = a_bSnapToGridChecker;
	wxString strCellValue = m_bSnapToGridChecker ? _("true") : _("false");
	m_pOptionsGrid->SetCellValue( option_snap_to_grid, 0, strCellValue );
}

bool
GDTOptionsDialog::GetSnapToGridChecker()
{
	m_bSnapToGridChecker = ConvertToBool( option_snap_to_grid, m_bSnapToGridChecker );

	return m_bSnapToGridChecker;
}

// Set and get show grid checker.
void
GDTOptionsDialog::SetShowGridChecker( bool a_bShowGridChecker )
{
	if( !m_pOptionsGrid )
		return;

	m_bShowGridChecker = a_bShowGridChecker;
	wxString strCellValue = m_bShowGridChecker ? _("true") : _("false");
	m_pOptionsGrid->SetCellValue( option_show_grid, 0, strCellValue );
}

bool
GDTOptionsDialog::GetShowGridChecker()
{
	m_bShowGridChecker = ConvertToBool( option_show_grid, m_bShowGridChecker );

	return m_bShowGridChecker;
}

// Set and get including selection checker.
void
GDTOptionsDialog::SetIncludingSelection( bool a_bIncludingSelectionChecker )
{
	if( !m_pOptionsGrid )
		return;

	m_bIncludingSelectionChecker = a_bIncludingSelectionChecker;
	wxString strCellValue = m_bIncludingSelectionChecker ? _("true") : _("false");
	m_pOptionsGrid->SetCellValue( option_including_selection, 0, strCellValue );
}

bool
GDTOptionsDialog::GetIncludingSelection()
{
	m_bIncludingSelectionChecker = ConvertToBool( option_including_selection, m_bIncludingSelectionChecker );

	return m_bIncludingSelectionChecker;
}

// Set and get color.
void
GDTOptionsDialog::SetColor( GDTEditor::Color_Index a_Color )
{
	if( !m_pOptionsGrid )
		return;

	m_Color = a_Color;
	wxString strCellValue = _("Default");
	switch( m_Color )
	{
	case GDTEditor::brown_color_index:
		strCellValue = _("Color 1");
		break;

	case GDTEditor::yellow_color_index:
		strCellValue = _("Color 2");
		break;

	case GDTEditor::red_color_index:
		strCellValue = _("Color 3");
		break;

	case GDTEditor::green_color_index:
		strCellValue = _("Color 4");
		break;

	case GDTEditor::blue_color_index:
		strCellValue = _("Color 5");
		break;

	default:
		break;
	}
	m_pOptionsGrid->SetCellValue( option_color, 0, strCellValue );
}

GDTEditor::Color_Index
GDTOptionsDialog::GetColor()
{
	wxString strValue = GDT_EMPTY_WX_STRING;

	if( m_pOptionsGrid )
		strValue = m_pOptionsGrid->GetCellValue( option_color, 0 );

	if( strValue.IsEmpty() )
		return m_Color;

	if( strValue == _("Default") )
		m_Color = GDTEditor::default_color_index;
	else if( strValue == _("Color 1") )
		m_Color = GDTEditor::brown_color_index;
	else if( strValue == _("Color 2") )
		m_Color = GDTEditor::yellow_color_index;
	else if( strValue == _("Color 3") )
		m_Color = GDTEditor::red_color_index;
	else if( strValue == _("Color 4") )
		m_Color = GDTEditor::green_color_index;
	else if( strValue == _("Color 5") )
		m_Color = GDTEditor::blue_color_index;

	return m_Color;
}

// Set and get line style.
void
GDTOptionsDialog::SetLineStyle( GDTEditor::Line_Style a_LineStyle )
{
	if( !m_pOptionsGrid )
		return;

	m_LineStyle = a_LineStyle;
	wxString strCellValue = GDT_EMPTY_WX_STRING;
	switch( m_LineStyle )
	{
	case GDTEditor::solid_style:
		strCellValue = _("Solid");
		break;

	case GDTEditor::dotted_style:
		strCellValue = _("Dotted");
		break;

	case GDTEditor::transparent_style:
		strCellValue = _("Transparent");
		break;

	default:
		break;
	}
	m_pOptionsGrid->SetCellValue( option_line_style, 0, strCellValue );
}

GDTEditor::Line_Style
GDTOptionsDialog::GetLineStyle()
{
	wxString strValue = GDT_EMPTY_WX_STRING;

	if( m_pOptionsGrid )
		strValue = m_pOptionsGrid->GetCellValue( option_line_style, 0 );

	if( strValue.IsEmpty() )
		return m_LineStyle;

	if( strValue == _("Solid") )
		m_LineStyle = GDTEditor::solid_style;
	else if( strValue == _("Dotted") )
		m_LineStyle = GDTEditor::dotted_style;
	else if( strValue == _("Transparent") )
		m_LineStyle = GDTEditor::transparent_style;

	return m_LineStyle;
}

// Set and get line width.
void
GDTOptionsDialog::SetLineWidth( unsigned int a_uiLineWidth )
{
	if( !m_pOptionsGrid )
		return;

	m_uiLineWidth = a_uiLineWidth;
	wxString strCellValue = wxString::Format( _("%d"), m_uiLineWidth );
	m_pOptionsGrid->SetCellValue( option_line_width, 0, strCellValue );
}

unsigned int
GDTOptionsDialog::GetLineWidth()
{
	m_uiLineWidth = ConvertToUI( option_line_width, m_uiLineWidth );

	return m_uiLineWidth;
}

// Set and get filling checker.
void
GDTOptionsDialog::SetFillingChecker( bool a_bFillingChecker )
{
	if( !m_pOptionsGrid )
		return;

	m_bFillingChecker = a_bFillingChecker;
	wxString strCellValue = m_bFillingChecker ? _("true") : _("false");
	m_pOptionsGrid->SetCellValue( option_fill, 0, strCellValue );
}

bool
GDTOptionsDialog::GetFillingChecker()
{
	m_bFillingChecker = ConvertToBool( option_fill, m_bFillingChecker );

	return m_bFillingChecker;
}

// Set and get text font.
void
GDTOptionsDialog::SetTextFont( GDTEditor::Font_Family a_TextFont )
{
	if( !m_pOptionsGrid )
		return;

	m_TextFont = a_TextFont;
	wxString strCellValue = _("Default");
	switch( m_TextFont )
	{
	case GDTEditor::decorative_font:
		strCellValue = _("Decorative");
		break;

	case GDTEditor::roman_font:
		strCellValue = _("Roman");
		break;

	case GDTEditor::script_font:
		strCellValue = _("Script");
		break;

	case GDTEditor::swiss_font:
		strCellValue = _("Swiss");
		break;

	case GDTEditor::modern_font:
		strCellValue = _("Modern");
		break;

	case GDTEditor::teletype_font:
		strCellValue = _("Teletype");
		break;

	default:
		break;
	}
	m_pOptionsGrid->SetCellValue( option_text_font, 0, strCellValue );
}

GDTEditor::Font_Family
GDTOptionsDialog::GetTextFont()
{
	wxString strValue = GDT_EMPTY_WX_STRING;

	if( m_pOptionsGrid )
		strValue = m_pOptionsGrid->GetCellValue( option_text_font, 0 );

	if( strValue.IsEmpty() )
		return m_TextFont;

	if( strValue == _("Default") )
		m_TextFont = GDTEditor::default_font;
	if( strValue == _("Decorative") )
		m_TextFont = GDTEditor::decorative_font;
	else if( strValue == _("Roman") )
		m_TextFont = GDTEditor::roman_font;
	else if( strValue == _("Script") )
		m_TextFont = GDTEditor::script_font;
	else if( strValue == _("Swiss") )
		m_TextFont = GDTEditor::swiss_font;
	else if( strValue == _("Modern") )
		m_TextFont = GDTEditor::modern_font;
	else if( strValue == _("Teletype") )
		m_TextFont = GDTEditor::teletype_font;

	return m_TextFont;
}

// Set and get text points.
void
GDTOptionsDialog::SetTextPoints( unsigned int a_uiTextPoints )
{
	if( !m_pOptionsGrid )
		return;

	m_uiTextPoints = a_uiTextPoints;
	wxString strCellValue = wxString::Format( _("%d"), m_uiTextPoints );
	m_pOptionsGrid->SetCellValue( option_text_points, 0, strCellValue );
}

unsigned int
GDTOptionsDialog::GetTextPoints()
{
	m_uiTextPoints = ConvertToUI( option_text_points, m_uiTextPoints );

	return m_uiTextPoints;
}

// Set and get show states choosing control checker.
void
GDTOptionsDialog::SetShowStatesChoosingControl( bool a_bShowStatesChoosingControl )
{
	if( !m_pOptionsGrid )
		return;

	m_bShowStatesChoosingControl = a_bShowStatesChoosingControl;
	wxString strCellValue = m_bShowStatesChoosingControl ? _("true") : _("false");
#ifdef SET_EDIT_MODE
	m_pOptionsGrid->SetCellValue( options_show_states_choosing_control, 0, strCellValue );
#endif
}

bool
GDTOptionsDialog::GetShowStatesChoosingControl()
{
#ifdef SET_EDIT_MODE
	m_bShowStatesChoosingControl = ConvertToBool( options_show_states_choosing_control, m_bShowStatesChoosingControl );
#endif

	return m_bShowStatesChoosingControl;
}

// Function to initialize options grid size and items.
void
GDTOptionsDialog::InitializeOptionsGrid()
{
	if( !m_pOptionsGrid )
		return;

	// Create options grid.
	m_pOptionsGrid->CreateGrid( 0, 0 );
	m_pOptionsGrid->InsertCols( 0 );
	m_pOptionsGrid->SetColLabelSize( COLUMN_LABEL_SIZE );
	m_pOptionsGrid->SetColSize( 0, GRID_COLUMN_SIZE );
	m_pOptionsGrid->SetColLabelValue( 0, _("Option") );
	m_pOptionsGrid->SetColLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	m_pOptionsGrid->SetRowLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	m_pOptionsGrid->SetRowLabelSize( GRID_ROW_LABEL_SIZE );
	m_pOptionsGrid->SetDefaultRowSize( GRID_ROW_SIZE );

	wxArrayString strBool;
	strBool.Insert( _("false"), 0 );
	strBool.Insert( _("true"), 1 );

	// Add row for grid size.
	wxGridCellNumberEditor *pGridSizeEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
	m_pOptionsGrid->InsertRows( option_grid_size );
	m_pOptionsGrid->SetRowLabelValue( option_grid_size, _("Grid size") );
	m_pOptionsGrid->SetCellEditor( option_grid_size, 0, pGridSizeEditor );
	m_pOptionsGrid->SetCellAlignment( option_grid_size, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for snap to grid.
	wxGridCellChoiceEditor *pSnapToGridEditor = new wxGridCellChoiceEditor( strBool );
	m_pOptionsGrid->InsertRows( option_snap_to_grid );
	m_pOptionsGrid->SetRowLabelValue( option_snap_to_grid, _("Snap to grid") );
	m_pOptionsGrid->SetCellEditor( option_snap_to_grid, 0, pSnapToGridEditor );
	m_pOptionsGrid->SetCellAlignment( option_snap_to_grid, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for show grid.
	wxGridCellChoiceEditor *pShowGridEditor = new wxGridCellChoiceEditor( strBool );
	m_pOptionsGrid->InsertRows( option_show_grid );
	m_pOptionsGrid->SetRowLabelValue( option_show_grid, _("Show grid") );
	m_pOptionsGrid->SetCellEditor( option_show_grid, 0, pShowGridEditor );
	m_pOptionsGrid->SetCellAlignment( option_show_grid, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for including selection.
	wxGridCellChoiceEditor *pIncludingSelectionEditor = new wxGridCellChoiceEditor( strBool );
	m_pOptionsGrid->InsertRows( option_including_selection );
	m_pOptionsGrid->SetRowLabelValue( option_including_selection, _("Including selection") );
	m_pOptionsGrid->SetCellEditor( option_including_selection, 0, pIncludingSelectionEditor );
	m_pOptionsGrid->SetCellAlignment( option_including_selection, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for color.
	wxArrayString strColors;
	strColors.Insert( _("Default"), 0 );
	strColors.Insert( _("Color 1"), 1 );
	strColors.Insert( _("Color 2"), 2 );
	strColors.Insert( _("Color 3"), 3 );
	strColors.Insert( _("Color 4"), 4 );
	strColors.Insert( _("Color 5"), 5 );
	wxGridCellChoiceEditor *pColorEditor = new wxGridCellChoiceEditor( strColors );
	m_pOptionsGrid->InsertRows( option_color );
	m_pOptionsGrid->SetRowLabelValue( option_color, _("Graphics color") );
	m_pOptionsGrid->SetCellEditor( option_color, 0, pColorEditor );
	m_pOptionsGrid->SetCellAlignment( option_color, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for line style.
	wxArrayString strLineStyle;
	strLineStyle.Insert( _("Solid"), 0 );
	strLineStyle.Insert( _("Dotted"), 1 );
	strLineStyle.Insert( _("Transparent"), 2 );
	wxGridCellChoiceEditor *pLineStyleEditor = new wxGridCellChoiceEditor( strLineStyle );
	m_pOptionsGrid->InsertRows( option_line_style );
	m_pOptionsGrid->SetRowLabelValue( option_line_style, _("Graphics line style") );
	m_pOptionsGrid->SetCellEditor( option_line_style, 0, pLineStyleEditor );
	m_pOptionsGrid->SetCellAlignment( option_line_style, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for line width.
	wxGridCellNumberEditor *pLineWidthEditor = new wxGridCellNumberEditor( 1, MAXIMAL_INT_VALUE );
	m_pOptionsGrid->InsertRows( option_line_width );
	m_pOptionsGrid->SetRowLabelValue( option_line_width, _("Graphics line width") );
	m_pOptionsGrid->SetCellEditor( option_line_width, 0, pLineWidthEditor );
	m_pOptionsGrid->SetCellAlignment( option_line_width, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for filling.
	wxGridCellChoiceEditor *pFillEditor = new wxGridCellChoiceEditor( strBool );
	m_pOptionsGrid->InsertRows( option_fill );
	m_pOptionsGrid->SetRowLabelValue( option_fill, _("Graphics filling checker") );
	m_pOptionsGrid->SetCellEditor( option_fill, 0, pFillEditor );
	m_pOptionsGrid->SetCellAlignment( option_fill, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for text font.
	wxArrayString strTextFont;
	strTextFont.Insert( _("Default"), 0 );
	strTextFont.Insert( _("Decorative"), 1 );
	strTextFont.Insert( _("Roman"), 2 );
	strTextFont.Insert( _("Script"), 3 );
	strTextFont.Insert( _("Swiss"), 4 );
	strTextFont.Insert( _("Modern"), 5 );
	strTextFont.Insert( _("Teletype"), 6 );
	wxGridCellChoiceEditor *pTextFontEditor = new wxGridCellChoiceEditor( strTextFont );
	m_pOptionsGrid->InsertRows( option_text_font );
	m_pOptionsGrid->SetRowLabelValue( option_text_font, _("Text font family") );
	m_pOptionsGrid->SetCellEditor( option_text_font, 0, pTextFontEditor );
	m_pOptionsGrid->SetCellAlignment( option_text_font, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

	// Add row for text points.
	wxGridCellNumberEditor *pTextPointsEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
	m_pOptionsGrid->InsertRows( option_text_points );
	m_pOptionsGrid->SetRowLabelValue( option_text_points, _("Text font points") );
	m_pOptionsGrid->SetCellEditor( option_text_points, 0, pTextPointsEditor );
	m_pOptionsGrid->SetCellAlignment( option_text_points, 0, wxALIGN_LEFT, wxALIGN_CENTRE );

#ifdef SET_EDIT_MODE
	// Add row for show states choosing control.
	wxGridCellChoiceEditor *pShowStatesChoosingControlEditor = new wxGridCellChoiceEditor( strBool );
	m_pOptionsGrid->InsertRows( options_show_states_choosing_control );
	m_pOptionsGrid->SetRowLabelValue( options_show_states_choosing_control, _("Show states choosing control") );
	m_pOptionsGrid->SetCellEditor( options_show_states_choosing_control, 0, pShowStatesChoosingControlEditor );
	m_pOptionsGrid->SetCellAlignment( options_show_states_choosing_control, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
#endif
}

// Convert to unsigned integer.
unsigned int
GDTOptionsDialog::ConvertToUI( Options_Indexes a_Index, unsigned int a_uiOldValue )
{
	wxString strValue = GDT_EMPTY_WX_STRING;

	if( m_pOptionsGrid )
		strValue = m_pOptionsGrid->GetCellValue( a_Index, 0 );

	if( strValue.IsEmpty() )
		return a_uiOldValue;

	unsigned long ulRetValue;
	strValue.ToULong( &ulRetValue );

	return (unsigned int)ulRetValue;
}

// Convert to boolean.
bool
GDTOptionsDialog::ConvertToBool( Options_Indexes a_Index, bool a_bOldValue )
{
	wxString strValue = GDT_EMPTY_WX_STRING;

	if( m_pOptionsGrid )
		strValue = m_pOptionsGrid->GetCellValue( a_Index, 0 );

	if( strValue.IsEmpty() )
		return a_bOldValue;

	return ((strValue == _("true")) ? true : false);
}

// Function to process button clicked event.
void
GDTOptionsDialog::OnButtonClicked( wxCommandEvent &a_Event )
{
	if( a_Event.GetId() == ID_SET_DEFAULT )
		SetDefault();

	a_Event.Skip();
}

// Function to control set default.
void
GDTOptionsDialog::SetDefault()
{
	SetGridSize( 20 );
	SetSnapToGridChecker( true );
	SetShowGridChecker( true );
	SetIncludingSelection( true );
	SetColor( GDTEditor::default_color_index );
	SetLineStyle( GDTEditor::solid_style );
	SetLineWidth( 1 );
	SetFillingChecker( false );
	SetTextFont( GDTEditor::default_font );
	SetTextPoints( 12 );
}
