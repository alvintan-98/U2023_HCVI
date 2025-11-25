
#include "ControlsGlobalProperties.h"
#include "WorkingAreaWindow.h"
#include "CommandEngine.h"
#include "GDTEditableCustomControl.h"
#include "GDTEditableDCElem.h"
#include "GDTEditableDCPicture.h"

#include <algorithm>

#include "wx/dcclient.h"

bool
DataKeeping::numericStringCompare( const wxString &a_str1, const wxString &a_str2 )
{
	if( a_str1.IsNumber() && a_str2.IsNumber() )
	{
		long lNum1;
		bool bRet1 = a_str1.ToLong( &lNum1 );
		long lNum2;
		bool bRet2 = a_str2.ToLong( &lNum2 );

		if( bRet1 && bRet2 )
			return (lNum1 < lNum2);
	}

	return (a_str1 < a_str2);
}

// Default constructor.
DataKeeping::DataKeeping()
{
}

// Destructor.
DataKeeping::~DataKeeping()
{
	clearData();
}

// Adds the object pointer and column value to container.
void
DataKeeping::addData( GDTEditor::GDTEditableObject *a_pObject, const wxString &a_strValue )
{
	m_DataCont.push_back( std::make_pair( a_pObject, a_strValue ) );
	m_ValueCont.push_back( a_strValue );
}

// Sorts values and returns sorted container of objects pointers.
DataKeeping::ObjectsCont_t
DataKeeping::sortData()
{
	ObjectsCont_t retCont;

	// Sort values.
	std::sort( m_ValueCont.begin(), m_ValueCont.end(), numericStringCompare );

	// Combine sorted objects in container.
	ValueContIter_t it = m_ValueCont.begin();
	ValueContIter_t endIt = m_ValueCont.end();
	for( ; it != endIt; ++it )
	{
		DataContIter_t dataIt = std::find_if( m_DataCont.begin(), m_DataCont.end(), FindValueFunctor( *it ) );
		if( dataIt != m_DataCont.end() )
		{
			retCont.push_back( dataIt->first );
			m_DataCont.erase( dataIt );
		}
	}

	return retCont;
}

// Clears the data containers in class.
void
DataKeeping::clearData()
{
	m_DataCont.clear();
	m_ValueCont.clear();
}

bool PropertiesGlobal::ChangeSelectedRowsContainer::operator()( int a_iData )
{
	return (std::find( m_CompareCont.begin(), m_CompareCont.end(), a_iData ) != m_CompareCont.end() );
}

// Constructor.
PropertiesGlobal::PropertiesGlobal( wxWindow *a_pParent, wxWindowID a_ID,
								    PropertiesTypes a_PropType,
								    const wxPoint &a_Pos,
									const wxSize &a_Size,
									signed int a_Style,
									const wxString &a_strName )
: PropertiesBase( a_pParent, a_ID, a_PropType, a_Pos, a_Size, a_Style, a_strName )
, m_bIgnoreSelectionChanging( false )
{
	m_ObjType = global_property_object;
	Connect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( PropertiesGlobal::OnCellLeftClick ) );
	Connect( wxEVT_GRID_SELECT_CELL, wxGridEventHandler( PropertiesGlobal::OnSelectCell ) );
	Connect( wxEVT_GRID_LABEL_LEFT_CLICK, wxGridEventHandler( PropertiesGlobal::OnLabelLeftClick ) );
	Connect( wxEVT_GRID_RANGE_SELECT, wxGridRangeSelectEventHandler( PropertiesGlobal::OnSelectRange ) );
	Connect( wxEVT_KEY_DOWN, wxKeyEventHandler( PropertiesGlobal::OnGridKeyDown ) );
	Connect( wxEVT_SET_FOCUS, wxFocusEventHandler( PropertiesGlobal::OnSetFocus ) );
}

// Destructor.
PropertiesGlobal::~PropertiesGlobal()
{
	Disconnect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( PropertiesGlobal::OnCellLeftClick ) );
	Disconnect( wxEVT_GRID_SELECT_CELL, wxGridEventHandler( PropertiesGlobal::OnSelectCell ) );
	Disconnect( wxEVT_GRID_LABEL_LEFT_CLICK, wxGridEventHandler( PropertiesGlobal::OnLabelLeftClick ) );
	Disconnect( wxEVT_GRID_RANGE_SELECT, wxGridRangeSelectEventHandler( PropertiesGlobal::OnSelectRange ) );
	Disconnect( wxEVT_KEY_DOWN, wxKeyEventHandler( PropertiesGlobal::OnGridKeyDown ) );
	Disconnect( wxEVT_SET_FOCUS, wxFocusEventHandler( PropertiesGlobal::OnSetFocus ) );
}

// Create column and set size.
void
PropertiesGlobal::Initialize()
{
	CreateGrid( 0, 0 );
	SetColLabelSize( COLUMN_LABEL_SIZE );
	SetColLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	// SetRowLabelAlignment( wxALIGN_LEFT, wxALIGN_CENTRE );
	SetDefaultRowSize( ROW_SIZE );
	SetRowLabelSize( ROW_SIZE );

	// Initialize columns captions.
	InitColumnsCaptions();

	switch( m_PropType )
	{
	case controls_prop:
		CreateControlsColumns();
		break;

	case graphics_prop:
		CreateGraphicsColumns();
		break;

	case components_prop:
		CreateComponentsColumns();
		break;

	default:
		break;
	}

	SetSelectionMode( wxGrid::wxGridSelectRows );
}

// Set editable controls from received container.
void
PropertiesGlobal::SetEditableControls( const GDTEditor::GDTEditableControlsCont_t &a_ObjectsCont )
{
	SetEditableObjects( a_ObjectsCont );
}

// Set editable custom controls from received container.
void
PropertiesGlobal::SetEditableCustomControls( const GDTEditor::GDTEditableCustControlsCont_t &a_ObjectsCont )
{
	SetEditableObjects( a_ObjectsCont );
}

// Set editable DC elements from received container.
void
PropertiesGlobal::SetEditableDCElems( const GDTEditor::GDTEditableDCElemsCont_t &a_ObjectsCont )
{
	SetEditableObjects( a_ObjectsCont );
}

// Set editable DC pictures from received container.
void
PropertiesGlobal::SetEditableDCPictures( const GDTEditor::GDTEditableDCPicturesCont_t &a_ObjectsCont )
{
	SetEditableObjects( a_ObjectsCont );
}

// Set editable object.
void
PropertiesGlobal::SetEditableObject( GDTEditor::GDTEditableObject *a_pObject,
									 GDTEditor::Editable_Property a_PropType )
{
	if( !a_pObject )
		return;

	// Set current editable object.
	m_pCurrentObject = a_pObject;

// 	// Check object and property type state.
// 	if( (a_pObject != m_pCurrentObject) ||
// 		(a_PropType == GDTEditor::no_prop) )
	// Check object.
	if( m_ObjToIndexCont.find( a_pObject ) == m_ObjToIndexCont.end() )
		CreatePropertiesData();
	else
		ChangePropertyValue( a_PropType );
}

// Delete data of received object.
void
PropertiesGlobal::DeleteDataOfObject( GDTEditor::GDTEditableObject *a_pObject )
{
	// Save removed row index.
	if( m_ObjToIndexCont.find( a_pObject ) == m_ObjToIndexCont.end() )
		return;
	int iRemovedRowIndex = m_ObjToIndexCont[a_pObject];

	// Remove row from properties.
	DeleteRows( iRemovedRowIndex );

	// Remove values from container.
	m_ObjToIndexCont.erase( a_pObject );

	// Change row indexes in container.
	ObjectToIndexContIter_t it = m_ObjToIndexCont.begin();
	ObjectToIndexContIter_t endIt = m_ObjToIndexCont.end();
	for( ; it != endIt; ++it )
	{
		if( it->second > iRemovedRowIndex )
			--(it->second);
	}
}

// Select rows of corresponding objects.
void
PropertiesGlobal::SelectRowsOfObgects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
									   bool a_bSelect )
{
	/*
		Set in true because this function called from selection or deselection commands
		and without this member selection will back to commands.
	*/
	m_bIgnoreSelectionChanging = true;

	wxArrayInt indexesCont;

	// Look through received container get row index and select or deselect it.
	GDTEditor::GDTEditableObjectsContConstIter_t it = a_ObjectsCont.begin();
	GDTEditor::GDTEditableObjectsContConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( m_ObjToIndexCont.find( *it ) != m_ObjToIndexCont.end() )
		{
			wxGrid::SelectRow( m_ObjToIndexCont[*it], a_bSelect );
			if( a_bSelect )
			{
				if( std::find( m_SelectedRowsCont.begin(),
							   m_SelectedRowsCont.end(),
							   m_ObjToIndexCont[*it] ) ==
					m_SelectedRowsCont.end() )
				{
					m_SelectedRowsCont.push_back( m_ObjToIndexCont[*it] );
				}
			}
			else
			{
				indexesCont.push_back( m_ObjToIndexCont[*it] );
			}
		}
	}

	// Remove deselected rows from selected rows indexes container.
	if( !a_bSelect && !(m_SelectedRowsCont.empty()) )
	{
		std::remove_if( m_SelectedRowsCont.begin(),
						m_SelectedRowsCont.end(),
						ChangeSelectedRowsContainer( indexesCont ) );
	}

	m_bIgnoreSelectionChanging = false;
}

// Clear all selections.
void
PropertiesGlobal::ClearAllSelections()
{
	m_SelectedRowsCont.clear();
	ClearSelection();
}

// Returns editable property based on received row and column indexes.
GDTEditor::Editable_Property
PropertiesGlobal::GetEditableProperty( int a_iRowIndex, int a_iColIndex )
{
	// Editable object of given row index.
	//GDTEditor::GDTEditableObject *pObj = GDT_NULL;

	// Get and check editable object based on received index of row.
	/*ObjectToIndexContIter_t it = std::find_if( m_ObjToIndexCont.begin(), m_ObjToIndexCont.end(),
											   CheckIndexInContainer<GDTEditor::GDTEditableObject*>( a_iRowIndex ) );
	if( it != m_ObjToIndexCont.end() )
		pObj = it->first;*/

	// Get and check type of property based on received index of column.
	PropTypeToIndexContIter_t typeIt = std::find_if( m_FromPropTypeToIndexCont.begin(), m_FromPropTypeToIndexCont.end(),
													 CheckIndexInContainer<GDTEditor::Editable_Property>( a_iColIndex ) );
	if( typeIt != m_FromPropTypeToIndexCont.end() )
		return typeIt->first;

	return GDTEditor::no_prop;
}

// Get row and column indexes based on received editable property.
void
PropertiesGlobal::GetIndexesOfType( GDTEditor::Editable_Property a_PropType, int &a_iRowIndex, int &a_iColIndex )
{
	// Get corresponding row index from container.
	a_iRowIndex = -1;
	a_iColIndex = -1;

	if( !m_pCurrentObject )
		return;

	// Get row index.
	if( m_ObjToIndexCont.find( m_pCurrentObject ) == m_ObjToIndexCont.end() )
		return;
	a_iRowIndex = m_ObjToIndexCont[m_pCurrentObject];

	// Get column index.
	if( m_FromPropTypeToIndexCont.find( a_PropType ) == m_FromPropTypeToIndexCont.end() )
		return;
	a_iColIndex = m_FromPropTypeToIndexCont[a_PropType];
}

// Set current editable object by received index.
void
PropertiesGlobal::SetCurrentObject( int a_iIndex )
{
	ObjectToIndexContIter_t it = m_ObjToIndexCont.begin();
	ObjectToIndexContIter_t endIt = m_ObjToIndexCont.end();
	for( ; it != endIt; ++it )
	{
		if( it->second == a_iIndex )
		{
			m_pCurrentObject = it->first;
			break;
		}
	}
}

// Create properties data based on current editable object.
void
PropertiesGlobal::CreatePropertiesData()
{
	if( !m_pCurrentObject )
		return;

	wxArrayString strBool;
	strBool.Insert( _("false"), 0 );
	strBool.Insert( _("true"), 1 );

	// Get row index.
	int iRowIndex = (int)(m_ObjToIndexCont.size());

	// Check object type and compare with active type.
	if( ((m_pCurrentObject->getFamilyType() == GDTEditor::control_fam_type) ||
		 (m_pCurrentObject->getFamilyType() == GDTEditor::cust_control_fam_type)) &&
		(m_PropType == controls_prop) )
	{
		InsertRows( iRowIndex );
		SetRowLabelCustomSize( iRowIndex + 1 );

		// Set object type.
		std::string strType = m_pCurrentObject->getType();
		if( strType == Cntrl_Type_Text )
		{
			strType = Cntrl_Type_Text_From_File_Data;
		}
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop], false );
		SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop],
					  GDTEditor::g_stdStr2wxStr( strType ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop] );

		// Set object name.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop], false );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetName( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop] );

		// Set object x1 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetX1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop] );

		// Set object y1 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetY1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop] );

		// Set object width.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop], false );
		wxGridCellNumberEditor *pWidthEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop], pWidthEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetWidth( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop] );
		if( !(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_size )) &&
			!(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_size_width )) )
		{
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop] );
		}

		// Set object height.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop], false );
		wxGridCellNumberEditor *pHeightEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop], pHeightEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetHeight( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop] );
		if( !(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_size )) &&
			!(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_size_height )) )
		{
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop] );
		}

		// Set object tooltip data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tool_tip_prop], false );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tool_tip_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetToolTip( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tool_tip_prop] );

		// Set object chars count data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_chars ) )
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop], pEditor );
			SetComboCharsCount( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::chars_count_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object simulate enums data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::simulate_enums_prop], false );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::simulate_enums_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetSimulateEnums( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::simulate_enums_prop] );
		if( !(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_strings )) )
		{
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::simulate_enums_prop] );
		}

		// Set object custom state data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::cntrl_edit_custom_state ) )
		{
			wxArrayString strChoices;
			int iCount = m_pCurrentObject->getCustomStatesCount();
			for( int i = 0; i < iCount; ++i )
				strChoices.Insert( wxString::Format( _("%d"), i ), i );
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strChoices );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop], pEditor );
			SetCustomState( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::custom_state_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		m_ObjToIndexCont.insert( std::make_pair( m_pCurrentObject, iRowIndex ) );
	}
	else if( (m_pCurrentObject->getFamilyType() == GDTEditor::dc_elem_fam_type) &&
			 (m_PropType == graphics_prop) )
	{
		InsertRows( iRowIndex );
		SetRowLabelCustomSize( iRowIndex + 1 );

		// Set object type.
		std::string strType = m_pCurrentObject->getType();
		if( strType == Elem_Type_Text )
			strType = Elem_Type_Text_From_File_Data;
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop], false );
		SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop],
					  GDTEditor::g_stdStr2wxStr( strType ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::type_prop] );

		// Set object x1 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetX1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x1_prop] );

		// Set object y1 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetY1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y1_prop] );

		// Set object x2 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords ) ||
			m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords_no_size ) )
		{
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop],
						   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetX2( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::x2_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object y2 data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords ) ||
			m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords_no_size ) )
		{
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop],
						   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
			SetY2( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::y2_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object width.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop], false );
		wxGridCellNumberEditor *pWidthEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop], pWidthEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetWidth( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop] );
		if( !(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords )) )
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::width_prop] );
		}

		// Set object height.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop], false );
		wxGridCellNumberEditor *pHeightEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop], pHeightEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetHeight( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop] );
		if( !(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords )) )
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop], _("")/*_("0")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::height_prop] );
		}

		// Set object visibility checker.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::visible_prop], false );
		wxGridCellChoiceEditor *pVisibleEditor = new wxGridCellChoiceEditor( strBool );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::visible_prop], pVisibleEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::visible_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetVisibility( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::visible_prop] );

		// Set object color.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::color_prop], false );
		wxArrayString strColor;
		strColor.Insert( _("Default"), 0 );
		strColor.Insert( _("Color 1"), 1 );
		strColor.Insert( _("Color 2"), 2 );
		strColor.Insert( _("Color 3"), 3 );
		strColor.Insert( _("Color 4"), 4 );
		strColor.Insert( _("Color 5"), 5 );
		wxGridCellChoiceEditor *pColorEditor = new wxGridCellChoiceEditor( strColor );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::color_prop], pColorEditor );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::color_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetColor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::color_prop] );

		// Set object line style.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_style ) )
		{
			wxArrayString strLineStyle;
			strLineStyle.Insert( _("Solid"), 0 );
			strLineStyle.Insert( _("Dotted"), 1 );
			strLineStyle.Insert( _("Transparent"), 2 );
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strLineStyle );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop], pEditor );
			SetLineStyle( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop], _("")/*_("Solid")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_style_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object line width.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_width ) )
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop], pEditor );
			SetLineWidth( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop], _("")/*_("1")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::line_width_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object filling checker.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_fill ) )
		{
			wxGridCellChoiceEditor *pEditor = new wxGridCellChoiceEditor( strBool );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop], pEditor );
			SetFilling( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop], _("")/*_("false")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::fill_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object tag data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tag_prop], false );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tag_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetTag( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::tag_prop] );

		// Set object text string.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_string_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_string ) )
		{
			SetTextString( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_string_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_string_prop], GDT_EMPTY_WX_STRING );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_string_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_string_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object text font.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_family ) )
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
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop], pEditor );
			SetTextFont( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop], _("")/*("Default")*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_font_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		// Set object text points.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop], false );
		if( m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_points ) )
		{
			wxGridCellNumberEditor *pEditor = new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE );
			SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop], pEditor );
			SetTextPoints( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop] );
		}
		else
		{
			SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop], _("")/*0*/ );
			SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop] );
		}
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::text_points_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );

		m_ObjToIndexCont.insert( std::make_pair( m_pCurrentObject, iRowIndex ) );
	}
	else if( (m_pCurrentObject->getFamilyType() == GDTEditor::dc_picture_fam_type) &&
			 (m_PropType == components_prop) )
	{
		InsertRows( iRowIndex );
		SetRowLabelCustomSize( iRowIndex + 1 );

		// Set object name.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop], false );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
 		SetName( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop] );
// 		SetCellValue( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop],
// 					  GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getType() ) );
		SetInReadOnly( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::name_prop] );

		// Set object x offset data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_x_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_x_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_x_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetX1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_x_prop] );

		// Set object y offset data.
		SetCellOverflow( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_y_prop], false );
		SetCellEditor( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_y_prop],
					   new wxGridCellNumberEditor( 0, MAXIMAL_INT_VALUE ) );
		SetCellAlignment( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_y_prop],
						  wxALIGN_LEFT, wxALIGN_CENTRE );
		SetY1( iRowIndex, m_FromPropTypeToIndexCont[GDTEditor::offset_y_prop] );

		m_ObjToIndexCont.insert( std::make_pair( m_pCurrentObject, iRowIndex ) );
	}
}

// Destroy rows and data of them.
void
PropertiesGlobal::DestroyAllData()
{
	ClearSelection();
	m_pCurrentObject = GDT_NULL;

	// Delete rows.
	if( !(m_ObjToIndexCont.empty()) )
		DeleteRows( 0, (int)(m_ObjToIndexCont.size()) );

	m_ObjToIndexCont.clear();
}

// Select changed object.
void
PropertiesGlobal::SelectCurrentObject()
{
	if( !m_pCurrentObject )
		return;

	if( (m_SelectedRowsCont.size() == 1) &&
		(*(m_SelectedRowsCont.begin()) == m_ObjToIndexCont[m_pCurrentObject]) )
	{
		return;
	}

	// Select received object.
	GDTEditor::GDTEditableObjectsCont_t objCont;
	objCont.push_back( m_pCurrentObject );
	SelectObjects( objCont );
	objCont.clear();

	m_SelectedRowsCont.push_back( m_ObjToIndexCont[m_pCurrentObject] );
	wxGrid::SelectRow( m_ObjToIndexCont[m_pCurrentObject] );
}

// Function to set editable objects container.
template <class T>
void
PropertiesGlobal::SetEditableObjects( const T &a_ObjectsCont )
{
	typename T::const_iterator it = a_ObjectsCont.begin();
	typename T::const_iterator endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
		SetEditableObject( *it );
}

// Create controls columns.
void
PropertiesGlobal::CreateControlsColumns()
{
	// Initialize property types container for controls and call columns creating function.
	PropTypesCont_t propTypesCont;

	propTypesCont.push_back( GDTEditor::type_prop );
	propTypesCont.push_back( GDTEditor::name_prop );
	propTypesCont.push_back( GDTEditor::x1_prop );
	propTypesCont.push_back( GDTEditor::y1_prop );
	propTypesCont.push_back( GDTEditor::width_prop );
	propTypesCont.push_back( GDTEditor::height_prop );
	propTypesCont.push_back( GDTEditor::tool_tip_prop );
	propTypesCont.push_back( GDTEditor::chars_count_prop );
	propTypesCont.push_back( GDTEditor::simulate_enums_prop );
	propTypesCont.push_back( GDTEditor::custom_state_prop );

	CreateColumns( propTypesCont );
	propTypesCont.clear();
}

// Create graphics columns.
void
PropertiesGlobal::CreateGraphicsColumns()
{
	// Initialize property types container for graphics and call columns creating function.
	PropTypesCont_t propTypesCont;

	propTypesCont.push_back( GDTEditor::type_prop );
	propTypesCont.push_back( GDTEditor::x1_prop );
	propTypesCont.push_back( GDTEditor::y1_prop );
	propTypesCont.push_back( GDTEditor::x2_prop );
	propTypesCont.push_back( GDTEditor::y2_prop );
	propTypesCont.push_back( GDTEditor::width_prop );
	propTypesCont.push_back( GDTEditor::height_prop );
	propTypesCont.push_back( GDTEditor::visible_prop );
	propTypesCont.push_back( GDTEditor::color_prop );
	propTypesCont.push_back( GDTEditor::line_style_prop );
	propTypesCont.push_back( GDTEditor::line_width_prop );
	propTypesCont.push_back( GDTEditor::fill_prop );
	propTypesCont.push_back( GDTEditor::tag_prop );
	propTypesCont.push_back( GDTEditor::text_string_prop );
	propTypesCont.push_back( GDTEditor::text_font_prop );
	propTypesCont.push_back( GDTEditor::text_points_prop );

	CreateColumns( propTypesCont );
	propTypesCont.clear();
}

// Create components columns.
void
PropertiesGlobal::CreateComponentsColumns()
{
	// Initialize property types container for components and call columns creating function.
	PropTypesCont_t propTypesCont;

	propTypesCont.push_back( GDTEditor::name_prop );
	propTypesCont.push_back( GDTEditor::offset_x_prop );
	propTypesCont.push_back( GDTEditor::offset_y_prop );

	CreateColumns( propTypesCont );
	propTypesCont.clear();
}

// Create columns.
void
PropertiesGlobal::CreateColumns( const PropTypesCont_t &a_PropTypesCont )
{
	int iPos = 0;

	PropTypesContConstIter_t it = a_PropTypesCont.begin();
	PropTypesContConstIter_t endIt = a_PropTypesCont.end();
	for( ; it != endIt; ++it )
	{
		InsertCols( iPos );
		// SetColumnSize( iPos, *it );
		SetColSize( iPos, COLUMN_SIZE );
		SetColLabelValue( iPos, m_PropTypeToCaptionCont[*it] );
		m_FromPropTypeToIndexCont.insert( std::make_pair( *it, iPos ) );
		++iPos;
	}

	m_PropTypeToCaptionCont.clear();
}

// Set cell in read only mode.
void
PropertiesGlobal::SetInReadOnly( int a_iRowIndex, int a_iColIndex )
{
	SetReadOnly( a_iRowIndex, a_iColIndex );
	SetCellBackgroundColour( wxColor( 230, 230, 230 ), a_iRowIndex, a_iColIndex );
}

// Initialize columns captions.
void
PropertiesGlobal::InitColumnsCaptions()
{
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::type_prop, _("Type") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::name_prop, _("Name") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::x1_prop, _("X1") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::y1_prop, _("Y1") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::x2_prop, _("X2") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::y2_prop, _("Y2") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::tool_tip_prop, _("Tooltip") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::width_prop, _("Width") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::height_prop, _("Height") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::chars_count_prop, _("Chars count") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::simulate_enums_prop, _("Simulate enums") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::custom_state_prop, _("State") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::offset_x_prop, _("X offset") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::offset_y_prop, _("Y offset") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::visible_prop, _("Visible") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::color_prop, _("Color") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::line_style_prop, _("Line style") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::line_width_prop, _("Line width") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::fill_prop, _("Fill") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::text_string_prop, _("Text string") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::text_font_prop, _("Text font") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::text_points_prop, _("Text points") ) );
	m_PropTypeToCaptionCont.insert( std::make_pair( GDTEditor::tag_prop, _("Tag") ) );
}

// Set row label size based on received number.
void
PropertiesGlobal::SetRowLabelCustomSize( int a_iIndex )
{
	int iRowLabelSize = ROW_SIZE;

	// Convert received index to string.
	wxString strIndex = wxString::Format( _("%d"), a_iIndex );

	// Calculate text size.
	wxClientDC clientDC( this );
	int iTextWidth = 0;
	int iTextHeight = 0;
	clientDC.GetTextExtent( strIndex, &iTextWidth, &iTextHeight );

	// Set correct row label size.
	iRowLabelSize = gdt_edit_max( iRowLabelSize, iTextWidth );
	iRowLabelSize += ROW_LABEL_INCREASING_SIZE;
	SetRowLabelSize( iRowLabelSize );
}

// Functions to process grid events.
void
PropertiesGlobal::OnCellLeftClick( wxGridEvent &a_Event )
{
	a_Event.Skip();
}

void
PropertiesGlobal::OnSelectCell( wxGridEvent &a_Event )
{
	if( m_bIgnoreSelectionChanging )
	{
		a_Event.Skip();
		return;
	}

	int iRowIndex = a_Event.GetRow();

	if( (m_SelectedRowsCont.size() == 1) &&
		(*(m_SelectedRowsCont.begin()) == iRowIndex) )
	{
		a_Event.Skip();
		return;
	}

	// Clear selection from all objects.
	ClearSelectionFromPropertiesAndObjects();

	// Set current editable object.
	SetCurrentObject( iRowIndex );
	if( !m_pCurrentObject )
	{
		a_Event.Skip();
		return;
	}

	// Select current object.
	GDTEditor::GDTEditableObjectsCont_t objCont;
	objCont.push_back( m_pCurrentObject );
	SelectObjects( objCont );
	objCont.clear();

	m_SelectedRowsCont.push_back( iRowIndex );

	a_Event.Skip();
}

void
PropertiesGlobal::OnLabelLeftClick( wxGridEvent &a_Event )
{
	if( (a_Event.GetRow() == -1) && (a_Event.GetCol() == -1) )
	{
		// Clear selection from all objects.
		ClearSelectionFromPropertiesAndObjects();

		// Select all.
		GDTEditor::GDTEditableObjectsCont_t selectedObjectsCont;
		ObjectToIndexContIter_t it = m_ObjToIndexCont.begin();
		ObjectToIndexContIter_t endIt = m_ObjToIndexCont.end();
		for( ; it != endIt; ++it )
		{
			selectedObjectsCont.push_back( it->first );
			m_SelectedRowsCont.push_back( it->second );
		}

		SelectObjects( selectedObjectsCont );
		selectedObjectsCont.clear();
	}
	else
	{
		// Get sorting column index.
		int iColIndex = a_Event.GetCol();
		if( (iColIndex >= 0) && (iColIndex < GetNumberCols()) )
		{
			// Save current object.
			GDTEditor::GDTEditableObject *pCurrObj = m_pCurrentObject;

			// Clear selection from all objects.
			ClearSelectionFromPropertiesAndObjects();

			// Combine columns values and rows pointers in data object.
			DataKeeping dataKeep;
			int iRowsCount = GetNumberRows();
			for( int i = 0; i < iRowsCount; ++i )
			{
				m_pCurrentObject = GDT_NULL;
				SetCurrentObject( i );
				if( m_pCurrentObject )
					dataKeep.addData( m_pCurrentObject, GetCellValue( i, iColIndex ) );
			}

			// Sort data in object.
			DataKeeping::ObjectsCont_t sortedObjects = dataKeep.sortData();

			// Remove all rows from grid.
			DestroyAllData();

			// Add sorted rows into grid.
			DataKeeping::ObjectsContIter_t it = sortedObjects.begin();
			DataKeeping::ObjectsContIter_t endIt = sortedObjects.end();
			for( ; it != endIt; ++it )
			{
				m_pCurrentObject = *it;
				CreatePropertiesData();
			}

			// Clear selection from all objects.
			ClearSelectionFromPropertiesAndObjects();

			// Clear data from keeping object.
			dataKeep.clearData();

			// Restore current object.
			m_pCurrentObject = pCurrObj;
		}

		a_Event.Skip( false );
		return;
	}

	a_Event.Skip();
}

void
PropertiesGlobal::OnSelectRange( wxGridRangeSelectEvent &a_Event )
{
	if( m_bIgnoreSelectionChanging )
	{
		a_Event.Skip();
		return;
	}

	// Get selected rows.
	wxArrayInt selectedRowsCont;

	ObjectToIndexContIter_t it = m_ObjToIndexCont.begin();
	ObjectToIndexContIter_t endIt = m_ObjToIndexCont.end();
	for( ; it != endIt; ++it )
	{
		if( IsInSelection( it->second, 0 ) )
			selectedRowsCont.push_back( it->second );
	}

	// Calculate deselected rows.
	wxArrayInt deselectedRowsCont = m_SelectedRowsCont;

	if( !(deselectedRowsCont.empty()) )
	{
		std::remove_if( deselectedRowsCont.begin(),
						deselectedRowsCont.end(),
						ChangeSelectedRowsContainer( selectedRowsCont ) );
	}

	// Update selected rows indexes.
	m_SelectedRowsCont.clear();
	m_SelectedRowsCont = selectedRowsCont;

	// Deselect and select objects.
	GDTEditor::GDTEditableObjectsCont_t deselectedObjectsCont;
	GetObjectsByIndexes( deselectedRowsCont, deselectedObjectsCont );
	GDTEditor::GDTEditableObjectsCont_t selectedObjectsCont;
	GetObjectsByIndexes( selectedRowsCont, selectedObjectsCont );

	SelectObjects( deselectedObjectsCont, false );
	SelectObjects( selectedObjectsCont );

	deselectedObjectsCont.clear();
	selectedObjectsCont.clear();
	deselectedRowsCont.clear();
	selectedRowsCont.clear();

	a_Event.Skip();
}

void
PropertiesGlobal::OnGridKeyDown( wxKeyEvent &a_Event )
{
#if 0
	switch( a_Event.GetKeyCode() )
	{
	case WXK_SHIFT:
	case WXK_CONTROL:
	case WXK_ALT:
	case WXK_UP:
	case WXK_DOWN:
	case WXK_RIGHT:
	case WXK_LEFT:
	case WXK_PAGEUP:
	case WXK_PAGEDOWN:
	case WXK_HOME:
	case WXK_END:
		a_Event.Skip();
		return;

	default:
		break;
	}
	// Clear selection from all objects.
	ClearSelectionFromPropertiesAndObjects();
#else
	// Clear selection from all objects.
	if( a_Event.GetKeyCode() == WXK_ESCAPE )
		ClearSelectionFromPropertiesAndObjects();
#endif

#ifdef __WINDOWS__
	if( GetNumberRows() != 0 )
		a_Event.Skip();
#else
	a_Event.Skip();
#endif
}

// Process set focus event.
void
PropertiesGlobal::OnSetFocus( wxFocusEvent &a_Event )
{
	a_Event.Skip();

	// Unset control editing.
	if( m_pWorkingArea )
		m_pWorkingArea->UnsetEditModeFromControl();
}

// Select or deselect objects.
void
PropertiesGlobal::SelectObjects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
								 bool a_bSelect )
{
	if( !m_pCommandEngine || a_ObjectsCont.empty() )
		return;

	// Check selection checker.
	if( a_bSelect )
	{
		// Select objects.
		GDTEditor::ActionDataSelect actionDataSel;
		actionDataSel.setByCoordsSelectionChecker( false );
		actionDataSel.setEditableObjectsContainer( a_ObjectsCont );
		actionDataSel.setWorkingArea( m_pWorkingArea );
		actionDataSel.setFromGloablPropCallChecker( true );
		try
		{
			m_pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		// Deselect objects.
		GDTEditor::ActionData actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setEditableObjectsContainer( a_ObjectsCont );
		actionData.setFromGloablPropCallChecker( true );
		try
		{
			m_pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
}

// Clear selection from properties and objects.
void
PropertiesGlobal::ClearSelectionFromPropertiesAndObjects()
{
	if( !m_pCommandEngine )
		return;

	// Deselect objects.
	GDTEditor::ActionData actionData;
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setFromGloablPropCallChecker( true );
	try
	{
		m_pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
	}
	catch( GDTEditor::ErrorProcessor er )
	{
	}

	// Get parent.
	ControlsGlobalProperties *pParent = static_cast<ControlsGlobalProperties*>( GetParent() );
	if( pParent )
		pParent->ClearSelectionFromAllProperties();

	m_SelectedRowsCont.clear();
}

// Get objects container by received indexes container.
void
PropertiesGlobal::GetObjectsByIndexes( const wxArrayInt &a_IndexesCont,
									   GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont ) const
{
	ObjectToIndexContConstIter_t it = m_ObjToIndexCont.begin();
	ObjectToIndexContConstIter_t endIt = m_ObjToIndexCont.end();
	for( ; it != endIt; ++it )
	{
		if( std::find( a_IndexesCont.begin(),
					   a_IndexesCont.end(),
					   it->second ) !=
			a_IndexesCont.end() )
		{
			a_ObjectsCont.push_back( it->first );
		}
	}
}

// Calls when edit control is hidden.
void
PropertiesGlobal::EditControlHidden()
{
	PropertiesBase::EditControlHidden();

	Refresh();
}
