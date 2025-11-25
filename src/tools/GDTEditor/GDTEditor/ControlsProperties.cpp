#include "ControlsProperties.h"
#include "WorkingAreaWindow.h"

#include <algorithm>

#define MINIMAL_AVAILABLE_COL_SIZE				50
#define COLUMN_MARGIN							10

// Constructor.
ControlsProperties::ControlsProperties( wxWindow *a_pParent, wxWindowID a_ID,
									    PropertiesTypes a_PropType,
									    const wxPoint &a_Pos,
										const wxSize &a_Size,
										signed int a_Style,
										const wxString &a_strName )
: PropertiesBase( a_pParent, a_ID, a_PropType, a_Pos, a_Size, a_Style, a_strName )
{
	Connect( wxEVT_SIZE, wxSizeEventHandler( ControlsProperties::OnSize ) );
	Connect( wxEVT_SET_FOCUS, wxFocusEventHandler( ControlsProperties::OnSetFocus ) );
}

// Destructor.
ControlsProperties::~ControlsProperties()
{
	Disconnect( wxEVT_SIZE, wxSizeEventHandler( ControlsProperties::OnSize ) );
	Disconnect( wxEVT_SET_FOCUS, wxFocusEventHandler( ControlsProperties::OnSetFocus ) );
}

// Create column and set size.
void
ControlsProperties::Initialize()
{
	// Create grid and initialize column.
	CreateGrid( 0, 0 );
	InsertCols( 0 );
	SetColLabelSize( COLUMN_LABEL_SIZE );
	SetColSize( 0, MINIMAL_AVAILABLE_COL_SIZE );
	SetColLabelValue( 0, _("Value") );
	SetColLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	SetRowLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	SetRowLabelSize( ROW_LABEL_SIZE );
	SetDefaultRowSize( ROW_SIZE );
}

// Set editable object.
void
ControlsProperties::SetEditableObject( GDTEditor::GDTEditableObject *a_pObject,
									   GDTEditor::Editable_Property a_PropType )
{
	// Check object and property type state.
	if( !a_pObject ||
		(a_pObject != m_pCurrentObject) ||
		(a_PropType == GDTEditor::no_prop) )
	{
		DestroyAllData();

		// Set current editable object.
		m_pCurrentObject = a_pObject;

		if( !a_pObject )
			return;
		else if( a_PropType == GDTEditor::no_prop )
		{
#ifdef NEW_EDIT_TYPE_CODE
			InitEditableDataTypeCont();
			IntersectEditableDataContainers( m_pCurrentObject->getEditableDataTypes() );
#else
			m_EditableDataTypeCont.clear();
			m_EditableDataTypeCont = m_pCurrentObject->getEditableDataTypes();
#endif
			CreatePropertiesData();
		}
	}
	else
	{
		if( m_pCurrentObject && m_pCurrentObject->isSelected() )
			ChangePropertyValue( a_PropType );
	}
}

// Set editable objects container.
void
ControlsProperties::SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t a_ObjectsCont,
									    GDTEditor::Editable_Property a_PropType )
{
	// Check if in container only one object process it fully.
	if( a_ObjectsCont.size() == 1 )
	{
		SetEditableObject( *(a_ObjectsCont.begin()), a_PropType );
	}
	/*
		If more than one object received then just create corresponding controls.
		Don't change values of existing because only this property can send command to more than one control in a time.
		The only exception is moving command but in this case values should be empty.
	*/
	else if( !(a_ObjectsCont.empty()) && (a_PropType == GDTEditor::no_prop) )
	{
		DestroyAllData();

		m_ObjectsCont = a_ObjectsCont;

#ifdef NEW_EDIT_TYPE_CODE
		InitEditableDataTypeCont();
		// Combine editable data types.
		GDTEditor::GDTEditableObjectsContConstIter_t it = m_ObjectsCont.begin();
		GDTEditor::GDTEditableObjectsContConstIter_t endIt = m_ObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			IntersectEditableDataContainers( (*it)->getEditableDataTypes() );
		}
#else
		m_EditableDataTypeCont = (*(m_ObjectsCont.begin()))->getEditableDataTypes();
		// Combine editable data types.
		GDTEditor::GDTEditableObjectsContConstIter_t it = m_ObjectsCont.begin();
		GDTEditor::GDTEditableObjectsContConstIter_t endIt = m_ObjectsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			IntersectEditableDataContainers( (*it)->getEditableDataTypes() );
		}
#endif

		CreatePropertiesData();
	}
	else if( a_ObjectsCont.empty() )
	{
		DestroyAllData();
	}
}

// Returns editable property based on received row and column indexes.
GDTEditor::Editable_Property
ControlsProperties::GetEditableProperty( int a_iRowIndex, int a_iColIndex )
{
	// Get and check type of property based on received index of row.
	PropTypeToIndexContIter_t it = std::find_if( m_FromPropTypeToIndexCont.begin(), m_FromPropTypeToIndexCont.end(),
												 CheckIndexInContainer<GDTEditor::Editable_Property>( a_iRowIndex ) );
	if( it != m_FromPropTypeToIndexCont.end() )
		return it->first;

	return GDTEditor::no_prop;
}

// Get row and column indexes based on received editable property.
void
ControlsProperties::GetIndexesOfType( GDTEditor::Editable_Property a_PropType, int &a_iRowIndex, int &a_iColIndex )
{
	// Get corresponding row index from container.
	a_iRowIndex = -1;
	a_iColIndex = 0;
	if( m_FromPropTypeToIndexCont.find( a_PropType ) == m_FromPropTypeToIndexCont.end() )
		return;
	a_iRowIndex = m_FromPropTypeToIndexCont[a_PropType];
}

// Create properties data based on current editable object.
void
ControlsProperties::CreatePropertiesData()
{
	// Check received object editing data and create corresponding cell.
	int iCurrentIndex = 0;

	try
	{
		wxArrayString strBool;
		strBool.Insert( _("false"), 0 );
		strBool.Insert( _("true"), 1 );

		if( m_pCurrentObject )
		{
			// Create cell for name.
#ifdef NEW_EDIT_TYPE_CODE
			if( IsEditableDataTypeExists( GDTEditor::name_prop ) )
#else
			if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_name ) )
#endif
			{
				InsertRows( iCurrentIndex );
				SetRowLabelValue( iCurrentIndex, _("Name") );
				SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
				SetName( iCurrentIndex, 0 );
				m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::name_prop, iCurrentIndex ) );
				++iCurrentIndex;
			}
		}

		// Create cells for start and end coordinates name.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::x1_prop ) )
		{
			// Insert X1.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("X1") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetX1( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::x1_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		if( IsEditableDataTypeExists( GDTEditor::y1_prop ) )
		{
			// Insert Y1.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Y1") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetY1( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::y1_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		if( IsEditableDataTypeExists( GDTEditor::x2_prop ) )
		{
			// Insert X2.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("X2") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetX2( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::x2_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		if( IsEditableDataTypeExists( GDTEditor::y2_prop ) )
		{
			// Insert Y2.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Y2") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetY2( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::y2_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_coords ) ||
			IsEditableDataTypeExists( GDTEditor::cntrl_edit_coords_start ) ||
			IsEditableDataTypeExists( GDTEditor::elem_edit_coords ) ||
			IsEditableDataTypeExists( GDTEditor::elem_edit_coords_no_size ) ||
			IsEditableDataTypeExists( GDTEditor::elem_edit_coords_start ) )
		{
			// Insert X1.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("X1") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetX1( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::x1_prop, iCurrentIndex ) );
			++iCurrentIndex;

			// Insert Y1.
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Y1") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetY1( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::y1_prop, iCurrentIndex ) );
			++iCurrentIndex;

			// Insert end coordinates.
			if( IsEditableDataTypeExists( GDTEditor::elem_edit_coords ) ||
				IsEditableDataTypeExists( GDTEditor::elem_edit_coords_no_size ) )
			{
				// Insert X2.
				InsertRows( iCurrentIndex );
				SetRowLabelValue( iCurrentIndex, _("X2") );
				SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
				SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
				SetX2( iCurrentIndex, 0 );
				m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::x2_prop, iCurrentIndex ) );
				++iCurrentIndex;

				// Insert Y2.
				InsertRows( iCurrentIndex );
				SetRowLabelValue( iCurrentIndex, _("Y2") );
				SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
				SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
				SetY2( iCurrentIndex, 0 );
				m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::y2_prop, iCurrentIndex ) );
				++iCurrentIndex;
			}
		}
#endif

		// Create cell for width.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::width_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_size ) ||
			IsEditableDataTypeExists( GDTEditor::cntrl_edit_size_width ) )
#endif
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Width") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetWidth( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::width_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for height.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::height_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_size ) ||
			IsEditableDataTypeExists( GDTEditor::cntrl_edit_size_height ) )
#endif
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Height") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetHeight( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::height_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for tool pip.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::tool_tip_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_tooltip ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Tooltip") );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetToolTip( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::tool_tip_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for chars count.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::chars_count_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_chars ) )
#endif
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Chars count") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetComboCharsCount( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::chars_count_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for simulation enums.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::simulate_enums_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_strings ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Simulate enums") );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetSimulateEnums( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::simulate_enums_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		if( m_pCurrentObject )
		{
			// Create cell for custom state.
#ifdef NEW_EDIT_TYPE_CODE
			if( IsEditableDataTypeExists( GDTEditor::custom_state_prop ) )
#else
			if( IsEditableDataTypeExists( GDTEditor::cntrl_edit_custom_state ) )
#endif
			{
				wxArrayString strChoices;
				int iCount = m_pCurrentObject->getCustomStatesCount();
				for( int i = 0; i < iCount; ++i )
					strChoices.Insert( wxString::Format( _("%d"), i ), i );
				wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strChoices );
				InsertRows( iCurrentIndex );
				SetRowLabelValue( iCurrentIndex, _("State") );
				SetCellEditor( iCurrentIndex, 0, pEditor );
				SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
				SetCustomState( iCurrentIndex, 0 );
				m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::custom_state_prop, iCurrentIndex ) );
				++iCurrentIndex;
			}
		}

		// Create cell for x offset.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::offset_x_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::pic_edit_offx ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("X offset") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetOffsetX( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::offset_x_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for y offset.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::offset_y_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::pic_edit_offy ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Y offset") );
			SetCellEditor( iCurrentIndex, 0, new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetOffsetY( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::offset_y_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for visibility.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::visible_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_visible ) )
#endif
		{
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strBool );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Visible") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetVisibility( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::visible_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for color.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::color_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_color ) )
#endif
		{
			wxArrayString strChoices;
			strChoices.Insert( _("Default"), 0 );
			strChoices.Insert( _("Color 1"), 1 );
			strChoices.Insert( _("Color 2"), 2 );
			strChoices.Insert( _("Color 3"), 3 );
			strChoices.Insert( _("Color 4"), 4 );
			strChoices.Insert( _("Color 5"), 5 );
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strChoices );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Color") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetColor( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::color_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for line style.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::line_style_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_style ) )
#endif
		{
			wxArrayString strChoices;
			strChoices.Insert( GDT_EMPTY_WX_STRING, 0 );
			strChoices.Insert( _("Solid"), 1 );
			strChoices.Insert( _("Dotted"), 2 );
			strChoices.Insert( _("Transparent"), 3 );
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strChoices );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Line style") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetLineStyle( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::line_style_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for line width.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::line_width_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_width ) )
#endif
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Line width") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetLineWidth( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::line_width_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for filling.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::fill_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_fill ) )
#endif
		{
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strBool );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Fill") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetFilling( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::fill_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for text string.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::text_string_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_string ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Text string") );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetTextString( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::text_string_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for text font family.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::text_font_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_family ) )
#endif
		{
			wxArrayString strChoices;
			strChoices.Insert( _("Default"), 0 );
			strChoices.Insert( _("Decorative"), 1 );
			strChoices.Insert( _("Roman"), 2 );
			strChoices.Insert( _("Script"), 3 );
			strChoices.Insert( _("Swiss"), 4 );
			strChoices.Insert( _("Modern"), 5 );
			strChoices.Insert( _("Teletype"), 6 );
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strChoices );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Text font") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetTextFont( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::text_font_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for text points.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::text_points_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_points ) )
#endif
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Text points") );
			SetCellEditor( iCurrentIndex, 0, pEditor );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetTextPoints( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::text_points_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}

		// Create cell for tag.
#ifdef NEW_EDIT_TYPE_CODE
		if( IsEditableDataTypeExists( GDTEditor::tag_prop ) )
#else
		if( IsEditableDataTypeExists( GDTEditor::elem_edit_tag ) )
#endif
		{
			InsertRows( iCurrentIndex );
			SetRowLabelValue( iCurrentIndex, _("Tag") );
			SetCellAlignment( iCurrentIndex, 0, wxALIGN_LEFT, wxALIGN_CENTRE );
			SetTag( iCurrentIndex, 0 );
			m_FromPropTypeToIndexCont.insert( std::make_pair( GDTEditor::tag_prop, iCurrentIndex ) );
			++iCurrentIndex;
		}
	}
	catch( std::bad_alloc const& )
	{
		DestroyAllData();
	}
}

// Destroy rows and data of them.
void
ControlsProperties::DestroyAllData()
{
	if( !(m_FromPropTypeToIndexCont.empty()) )
	{
		m_pCurrentObject = GDT_NULL;
		DeleteRows( 0, (int)(m_FromPropTypeToIndexCont.size()) );
		m_FromPropTypeToIndexCont.clear();
		m_EditableDataTypeCont.clear();
		m_ObjectsCont.clear();
	}
}

// Process resize event.
void
ControlsProperties::OnSize( wxSizeEvent &a_Event )
{
	a_Event.Skip();

	// Get grid width and calculate current column size.
	int iWidth = GetClientSize().GetWidth();
	iWidth -= (ROW_LABEL_SIZE + COLUMN_MARGIN);

	// Check current width with minimal available width of column.
	if( iWidth < MINIMAL_AVAILABLE_COL_SIZE )
		iWidth = MINIMAL_AVAILABLE_COL_SIZE;

	// Set new width for column.
	SetColSize( 0, iWidth );
}

// Process set focus event.
void
ControlsProperties::OnSetFocus( wxFocusEvent &a_Event )
{
	a_Event.Skip();

	// Unset control editing.
	if( m_pWorkingArea )
		m_pWorkingArea->UnsetEditModeFromControl();
}
