#include "PropertiesBase.h"
#include "WorkingAreaWindow.h"
#include "CommandEngine.h"

#include "wx/textctrl.h"

#include <algorithm>

// Constructor.
PropertiesBase::PropertiesBase( wxWindow *a_pParent, wxWindowID a_ID,
							    PropertiesTypes a_PropType,
							    const wxPoint &a_Pos,
								const wxSize &a_Size,
								signed int a_Style,
								const wxString &a_strName )
: wxGrid( a_pParent, a_ID, a_Pos, a_Size, a_Style, a_strName )
, m_PropType( a_PropType )
, m_pWorkingArea( GDT_NULL )
, m_pCommandEngine( GDT_NULL )
, m_pCurrentObject( GDT_NULL )
, m_ObjType(controls_property_object)
#ifdef NEW_EDIT_TYPE_CODE
, m_bControlCoordsExists( false )
, m_bElementCoordsExists( false )
#endif
, m_bIgnore0Checker( false )
{
	Connect( wxEVT_GRID_CELL_CHANGE, wxGridEventHandler( PropertiesBase::OnCellValueChanged ) );
	Connect( wxEVT_GRID_EDITOR_SHOWN, wxGridEventHandler( PropertiesBase::OnCellEditorShown ) );
	Connect( wxEVT_GRID_EDITOR_HIDDEN, wxGridEventHandler( PropertiesBase::OnCellEditorHidden ) );
}

// Destructor.
PropertiesBase::~PropertiesBase()
{
	Disconnect( wxEVT_GRID_CELL_CHANGE, wxGridEventHandler( PropertiesBase::OnCellValueChanged ) );
	Disconnect( wxEVT_GRID_EDITOR_SHOWN, wxGridEventHandler( PropertiesBase::OnCellEditorShown ) );
	Disconnect( wxEVT_GRID_EDITOR_HIDDEN, wxGridEventHandler( PropertiesBase::OnCellEditorHidden ) );

	DestroyAllData();
}

// Create column and set size.
void
PropertiesBase::Initialize()
{
}

// Set editable controls from received container.
void
PropertiesBase::SetEditableControls( const GDTEditor::GDTEditableControlsCont_t &/*a_ObjectsCont*/ )
{
}

// Set editable custom controls from received container.
void
PropertiesBase::SetEditableCustomControls( const GDTEditor::GDTEditableCustControlsCont_t &/*a_ObjectsCont*/ )
{
}

// Set editable DC elements from received container.
void
PropertiesBase::SetEditableDCElems( const GDTEditor::GDTEditableDCElemsCont_t &/*a_ObjectsCont*/ )
{
}

// Set editable DC pictures from received container.
void
PropertiesBase::SetEditableDCPictures( const GDTEditor::GDTEditableDCPicturesCont_t &/*a_ObjectsCont*/ )
{
}

// Set editable object.
void
PropertiesBase::SetEditableObject( GDTEditor::GDTEditableObject * /*a_pObject*/,
								   GDTEditor::Editable_Property /*a_PropType*/ )
{
}

// Set editable objects container.
void
PropertiesBase::SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t /*a_ObjectsCont*/,
								    GDTEditor::Editable_Property /*a_PropType*/ )
{
}

// Delete data of received object.
void
PropertiesBase::DeleteDataOfObject( GDTEditor::GDTEditableObject * /*a_pObject*/ )
{
}

// Delete all data.
void
PropertiesBase::DeleteAllData()
{
	DestroyAllData();
}

// Set working area.
void
PropertiesBase::SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;

	// Get command engine.
	m_pCommandEngine = m_pWorkingArea->GetCommandEngine();
}

// Returns editable property based on received row and column indexes.
GDTEditor::Editable_Property
PropertiesBase::GetEditableProperty( int /*a_iRowIndex*/, int /*a_iColIndex*/ )
{
	return GDTEditor::no_prop;
}

// Get row and column indexes based on received editable property.
void
PropertiesBase::GetIndexesOfType( GDTEditor::Editable_Property /*a_PropType*/, int &/*a_iRowIndex*/, int &/*a_iColIndex*/ )
{
}

// Set current editable object by received index.
void
PropertiesBase::SetCurrentObject( int /*a_iIndex*/ )
{
}

// Create properties data based on current editable object.
void
PropertiesBase::CreatePropertiesData()
{
}

// Process cells changing event.
void
PropertiesBase::OnCellValueChanged( wxGridEvent &a_Event )
{
	// Get changed row and value.
	int iRowIndex = a_Event.GetRow();
	int iColIndex = a_Event.GetCol();

	// Set current editable object by received index.
	SetCurrentObject( iRowIndex );
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	wxString strValue = GetCellValue( iRowIndex, iColIndex );

	GDTEditor::Editable_Property editableProp = GetEditableProperty( iRowIndex, iColIndex );

	// Ignore changing.
	if( m_bIgnore0Checker && (strValue == _("0")) )
	{
		if( (editableProp == GDTEditor::x1_prop) ||
			(editableProp == GDTEditor::y1_prop) ||
			(editableProp == GDTEditor::x2_prop) ||
			(editableProp == GDTEditor::y2_prop) ||
			(editableProp == GDTEditor::width_prop) ||
			(editableProp == GDTEditor::height_prop) ||
			(editableProp == GDTEditor::offset_x_prop) ||
			(editableProp == GDTEditor::offset_y_prop) ||
			(editableProp == GDTEditor::line_width_prop) ||
			(editableProp == GDTEditor::text_points_prop) )
		{
			m_bIgnore0Checker = false;
			SetCellValue( GDT_EMPTY_WX_STRING, iRowIndex, iColIndex );
			a_Event.Skip();
			return;
		}
	}

	// Check property type and call corresponding function to call command.
	switch( editableProp )
	{
	case GDTEditor::name_prop:
		SetName( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::x1_prop:
		SetX1( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::y1_prop:
		SetY1( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::x2_prop:
		SetX2( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::y2_prop:
		SetY2( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::tool_tip_prop:
		SetToolTip( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::width_prop:
		SetWidth( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::height_prop:
		SetHeight( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::chars_count_prop:
		SetComboCharsCount( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::simulate_enums_prop:
		SetSimulateEnums( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::custom_state_prop:
		SetCustomState( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::offset_x_prop:
		SetOffsetX( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::offset_y_prop:
		SetOffsetY( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::visible_prop:
		SetVisibility( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::color_prop:
		SetColor( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::line_style_prop:
		SetLineStyle( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::line_width_prop:
		SetLineWidth( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::fill_prop:
		SetFilling( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::text_string_prop:
		SetTextString( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::text_font_prop:
		SetTextFont( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::text_points_prop:
		SetTextPoints( iRowIndex, iColIndex, true, strValue );
		break;

	case GDTEditor::tag_prop:
		SetTag( iRowIndex, iColIndex, true, strValue );
		break;

	default:
		break;
	}

	// Select changed object.
	SelectCurrentObject();

	a_Event.Skip();
}

// Process cells editor shown event.
void
PropertiesBase::OnCellEditorShown( wxGridEvent &a_Event )
{
	m_bIgnore0Checker = false;
	wxString strValue = GetCellValue( a_Event.GetRow(), a_Event.GetCol() );
	if( (m_PropType == no_prop) && strValue.IsEmpty() )
	{
		// Check if before editing cell value is empty then ignore 0 for numeric controls.
		GDTEditor::Editable_Property editableProp = GetEditableProperty( a_Event.GetRow(), a_Event.GetCol() );
		if( (editableProp == GDTEditor::x1_prop) ||
			(editableProp == GDTEditor::y1_prop) ||
			(editableProp == GDTEditor::x2_prop) ||
			(editableProp == GDTEditor::y2_prop) ||
			(editableProp == GDTEditor::width_prop) ||
			(editableProp == GDTEditor::height_prop) ||
			(editableProp == GDTEditor::offset_x_prop) ||
			(editableProp == GDTEditor::offset_y_prop) ||
			(editableProp == GDTEditor::line_width_prop) ||
			(editableProp == GDTEditor::text_points_prop) )
		{
			m_bIgnore0Checker = true;
		}
	}

	a_Event.Skip();
}

// Process cells editor hidden event.
void
PropertiesBase::OnCellEditorHidden( wxGridEvent &a_Event )
{
	a_Event.Skip();

	EditControlHidden();
}

// Change property value based on current editable object and received property type.
void
PropertiesBase::ChangePropertyValue( GDTEditor::Editable_Property a_PropType )
{
	if( !m_pCurrentObject )
		return;

	// Get corresponding row and column indexes.
	int iRowIndex = -1;
	int iColIndex = -1;
	GetIndexesOfType( a_PropType, iRowIndex, iColIndex );
	if( (iRowIndex == -1) || (iColIndex == -1) )
		return;

	// Check property type and change corresponding row's value.
	switch( a_PropType )
	{
	case GDTEditor::name_prop:
		SetName( iRowIndex, iColIndex );
		break;

	case GDTEditor::x1_prop:
		SetX1( iRowIndex, iColIndex );
		break;

	case GDTEditor::y1_prop:
		SetY1( iRowIndex, iColIndex );
		break;

	case GDTEditor::x2_prop:
		if( (m_pCurrentObject->getFamilyType() == GDTEditor::dc_elem_fam_type) &&
			(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords ) ||
			 m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords_no_size )) )
		{
			SetX2( iRowIndex, iColIndex );
		}
		break;

	case GDTEditor::y2_prop:
		if( (m_pCurrentObject->getFamilyType() == GDTEditor::dc_elem_fam_type) &&
			(m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords ) ||
			 m_pCurrentObject->isEditableDataTypeSupported( GDTEditor::elem_edit_coords_no_size )) )
		{
			SetY2( iRowIndex, iColIndex );
		}
		break;

	case GDTEditor::tool_tip_prop:
		SetToolTip( iRowIndex, iColIndex );
		break;

	case GDTEditor::width_prop:
		SetWidth( iRowIndex, iColIndex );
		break;

	case GDTEditor::height_prop:
		SetHeight( iRowIndex, iColIndex );
		break;

	case GDTEditor::chars_count_prop:
		SetComboCharsCount( iRowIndex, iColIndex );
		break;

	case GDTEditor::simulate_enums_prop:
		SetSimulateEnums( iRowIndex, iColIndex );
		break;

	case GDTEditor::custom_state_prop:
		SetCustomState( iRowIndex, iColIndex );
		break;

	case GDTEditor::offset_x_prop:
		SetOffsetX( iRowIndex, iColIndex );
		break;

	case GDTEditor::offset_y_prop:
		SetOffsetY( iRowIndex, iColIndex );
		break;

	case GDTEditor::visible_prop:
		SetVisibility( iRowIndex, iColIndex );
		break;

	case GDTEditor::color_prop:
		SetColor( iRowIndex, iColIndex );
		break;

	case GDTEditor::line_style_prop:
		SetLineStyle( iRowIndex, iColIndex );
		break;

	case GDTEditor::line_width_prop:
		SetLineWidth( iRowIndex, iColIndex );
		break;

	case GDTEditor::fill_prop:
		SetFilling( iRowIndex, iColIndex );
		break;

	case GDTEditor::text_string_prop:
		SetTextString( iRowIndex, iColIndex );
		break;

	case GDTEditor::text_font_prop:
		SetTextFont( iRowIndex, iColIndex );
		break;

	case GDTEditor::text_points_prop:
		SetTextPoints( iRowIndex, iColIndex );
		break;

	case GDTEditor::tag_prop:
		SetTag( iRowIndex, iColIndex );
		break;

	default:
		break;
	}
}

// Destroy rows and data of them.
void
PropertiesBase::DestroyAllData()
{
}

// Select changed object.
void
PropertiesBase::SelectCurrentObject()
{
}

// Set data in property or call corresponding command.

// Set name.
void
PropertiesBase::SetName( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object name.
		GDTEditor::ActionDataRename actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setName( GDTEditor::g_wxStr2stdStr( a_strValue ) );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object name.
		try
		{
			m_pCommandEngine->runCommand( Rename_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
			SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getName() ) );
	}
}

// Set x1.
void
PropertiesBase::SetX1( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, x1_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getStartCoords().x() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getStartCoords().x();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getStartCoords().x() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getStartCoords().x() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set y1.
void
PropertiesBase::SetY1( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, y1_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getStartCoords().y() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getStartCoords().y();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getStartCoords().y() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getStartCoords().y() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set x2.
void
PropertiesBase::SetX2( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, x2_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getEndCoords().x() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getEndCoords().x();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getEndCoords().x() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getEndCoords().x() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set y2.
void
PropertiesBase::SetY2( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, y2_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getEndCoords().y() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getEndCoords().y();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getEndCoords().y() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getEndCoords().y() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set tool tip.
void
PropertiesBase::SetToolTip( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object tool tip data.
		GDTEditor::ActionDataToolTip actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setToolTipData( GDTEditor::g_wxStr2stdStr( a_strValue ) );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object tool tip data.
		try
		{
			m_pCommandEngine->runCommand( ChangeToolTip_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getToolTip() ) );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				std::string strToolTip = pObj->getToolTip();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( strToolTip != (*it)->getToolTip() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
					SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( pObj->getToolTip() ) );
			}
		}
	}
}

// Set width.
void
PropertiesBase::SetWidth( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, width_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strSize;
			strSize = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getWidth() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strSize );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE width = pObj->getWidth();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( width != (*it)->getWidth() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getWidth() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set height.
void
PropertiesBase::SetHeight( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, height_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strSize;
			strSize = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getHeight() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strSize );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE height = pObj->getHeight();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( height != (*it)->getHeight() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getHeight() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set combobox chars count.
void
PropertiesBase::SetComboCharsCount( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object chars count.
		GDTEditor::ActionDataCharsCount actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		unsigned long ulCharsCount = 0;
		a_strValue.ToULong( &ulCharsCount );
		actionData.setCharsCount( (GDTEditor::GDT_EDIT_INT)ulCharsCount );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object chars count.
		try
		{
			m_pCommandEngine->runCommand( ChangeCharsCount_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strChars;
			strChars = wxString::Format( _("%d"), m_pCurrentObject->getCharsCount() );
			SetCellValue( a_iRowIndex, a_iColIndex, strChars );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_INT charsCount = pObj->getCharsCount();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( charsCount != (*it)->getCharsCount() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), pObj->getCharsCount() );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set simulate enums.
void
PropertiesBase::SetSimulateEnums( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object name.
		GDTEditor::ActionDataSimulateEnums actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		unsigned long ulCharsCount = 0;
		a_strValue.ToULong( &ulCharsCount );
		actionData.setSimulateEnums( GDTEditor::g_wxStr2stdStr( a_strValue ) );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object simulate enums data.
		try
		{
			m_pCommandEngine->runCommand( ChangeSimulateEnums_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getSimulateEnumes() ) );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				std::string strSimulateEnums = pObj->getSimulateEnumes();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( strSimulateEnums != (*it)->getSimulateEnumes() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
					SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( pObj->getSimulateEnumes() ) );
			}
		}
	}
}

// Set custom state.
void
PropertiesBase::SetCustomState( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object custom state.
		GDTEditor::ActionDataCustomState actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		long lCustomState = 0;
		a_strValue.ToLong( &lCustomState );
		actionData.setCustomState( (int)lCustomState );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object custom state.
		try
		{
			m_pCommandEngine->runCommand( ChangeCustomState_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCustomState;
			strCustomState = wxString::Format( _("%d"), m_pCurrentObject->getCustomState() );
			SetCellValue( a_iRowIndex, a_iColIndex, strCustomState );
		}
	}
}

// Set offset x.
void
PropertiesBase::SetOffsetX( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, x1_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getStartCoords().x() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getStartCoords().x();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getStartCoords().x() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getStartCoords().x() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set offset y.
void
PropertiesBase::SetOffsetY( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		ChangeCoordsOrSizes( a_strValue, y1_type );
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strCoord;
			strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( m_pCurrentObject->getStartCoords().y() ) );
			SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::GDT_EDIT_DOUBLE coord = pObj->getStartCoords().y();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( coord != (*it)->getStartCoords().y() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strCoord;
					strCoord = wxString::Format( _("%d"), GDTEditor::g_roundToInt( pObj->getStartCoords().y() ) );
					SetCellValue( a_iRowIndex, a_iColIndex, strCoord );
				}
			}
		}
	}
}

// Set visibility.
void
PropertiesBase::SetVisibility( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object visibility.
		GDTEditor::ActionDataVisibility actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setVisiblityChecker( (a_strValue == _("true")) ? true : false );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object visibility.
		try
		{
			m_pCommandEngine->runCommand( ChangeVisibility_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strVisible = _("false");
			if( m_pCurrentObject->isVisible() )
				strVisible = _("true");
			SetCellValue( a_iRowIndex, a_iColIndex, strVisible );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				bool bVis = pObj->isVisible();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( bVis != (*it)->isVisible() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strVisible = _("false");
					if( pObj->isVisible() )
						strVisible = _("true");
					SetCellValue( a_iRowIndex, a_iColIndex, strVisible );
				}
			}
		}
	}
}

// Set color.
void
PropertiesBase::SetColor( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object color.
		GDTEditor::ActionDataColor actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		GDTEditor::Color_Index colorIndex = GDTEditor::default_color_index;
		if( a_strValue == _("Color 1") )
			colorIndex = GDTEditor::brown_color_index;
		else if( a_strValue == _("Color 2") )
			colorIndex = GDTEditor::yellow_color_index;
		else if( a_strValue == _("Color 3") )
			colorIndex = GDTEditor::red_color_index;
		else if( a_strValue == _("Color 4") )
			colorIndex = GDTEditor::green_color_index;
		else if( a_strValue == _("Color 5") )
			colorIndex = GDTEditor::blue_color_index;
		actionData.setColorIndex( colorIndex );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object color.
		try
		{
			m_pCommandEngine->runCommand( ChangeColor_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strColor = _("Default");

			switch( m_pCurrentObject->getColorIndex() )
			{
			case GDTEditor::brown_color_index:
				strColor = _("Color 1");
				break;

			case GDTEditor::yellow_color_index:
				strColor = _("Color 2");
				break;

			case GDTEditor::red_color_index:
				strColor = _("Color 3");
				break;

			case GDTEditor::green_color_index:
				strColor = _("Color 4");
				break;

			case GDTEditor::blue_color_index:
				strColor = _("Color 5");
				break;

			default:
				break;
			}

			SetCellValue( a_iRowIndex, a_iColIndex, strColor );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::Color_Index color = pObj->getColorIndex();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( color != (*it)->getColorIndex() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strColor = _("Default");

					switch( pObj->getColorIndex() )
					{
					case GDTEditor::brown_color_index:
						strColor = _("Color 1");
						break;

					case GDTEditor::yellow_color_index:
						strColor = _("Color 2");
						break;

					case GDTEditor::red_color_index:
						strColor = _("Color 3");
						break;

					case GDTEditor::green_color_index:
						strColor = _("Color 4");
						break;

					case GDTEditor::blue_color_index:
						strColor = _("Color 5");
						break;

					default:
						break;
					}

					SetCellValue( a_iRowIndex, a_iColIndex, strColor );
				}
			}
		}
	}
}

// Set line style.
void
PropertiesBase::SetLineStyle( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object line style.
		GDTEditor::ActionDataLineStyle actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		GDTEditor::Line_Style lineStyle = GDTEditor::no_style;
		if( a_strValue == _("Solid") )
			lineStyle = GDTEditor::solid_style;
		else if( a_strValue == _("Dotted") )
			lineStyle = GDTEditor::dotted_style;
		else if( a_strValue == _("Transparent") )
			lineStyle = GDTEditor::transparent_style;
		actionData.setLineStyle( lineStyle );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object line style.
		try
		{
			m_pCommandEngine->runCommand( ChangeLineStyle_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strLineStyle = GDT_EMPTY_WX_STRING;

			switch( m_pCurrentObject->getLineStyle() )
			{
			case GDTEditor::solid_style:
				strLineStyle = _("Solid");
				break;

			case GDTEditor::dotted_style:
				strLineStyle = _("Dotted");
				break;

			case GDTEditor::transparent_style:
				strLineStyle = _("Transparent");
				break;

			default:
				break;
			}

			SetCellValue( a_iRowIndex, a_iColIndex, strLineStyle );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::Line_Style lineStyle = pObj->getLineStyle();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( lineStyle != (*it)->getLineStyle() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strLineStyle = GDT_EMPTY_WX_STRING;

					switch( pObj->getLineStyle() )
					{
					case GDTEditor::solid_style:
						strLineStyle = _("Solid");
						break;

					case GDTEditor::dotted_style:
						strLineStyle = _("Dotted");
						break;

					case GDTEditor::transparent_style:
						strLineStyle = _("Transparent");
						break;

					default:
						break;
					}

					SetCellValue( a_iRowIndex, a_iColIndex, strLineStyle );
				}
			}
		}
	}
}

// Set line width.
void
PropertiesBase::SetLineWidth( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object line width.
		GDTEditor::ActionDataLineWidth actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		unsigned long ulLineWidth = 0;
		a_strValue.ToULong( &ulLineWidth );
		actionData.setLineWidth( (unsigned int)ulLineWidth );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object line width.
		try
		{
			m_pCommandEngine->runCommand( ChangeLineWidth_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strLineWidth = GDT_EMPTY_WX_STRING;

			strLineWidth = wxString::Format( _("%d"), m_pCurrentObject->getLineWidth() );
			SetCellValue( a_iRowIndex, a_iColIndex, strLineWidth );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				unsigned int uiLineWidth = pObj->getLineWidth();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( uiLineWidth != (*it)->getLineWidth() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strLineWidth = GDT_EMPTY_WX_STRING;

					strLineWidth = wxString::Format( _("%d"), pObj->getLineWidth() );
					SetCellValue( a_iRowIndex, a_iColIndex, strLineWidth );
				}
			}
		}
	}
}

// Set filling.
void
PropertiesBase::SetFilling( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object filling checker.
		GDTEditor::ActionDataFilling actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setFillingChecker( (a_strValue == _("true")) ? true : false );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object filling state.
		try
		{
			m_pCommandEngine->runCommand( ChangeFillingChecker_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strFill = _("false");
			if( m_pCurrentObject->getFillingChecker() )
				strFill = _("true");
			SetCellValue( a_iRowIndex, a_iColIndex, strFill );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				bool bFill = pObj->getFillingChecker();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( bFill != (*it)->getFillingChecker() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strFill = _("false");
					if( pObj->getFillingChecker() )
						strFill = _("true");
					SetCellValue( a_iRowIndex, a_iColIndex, strFill );
				}
			}
		}
	}
}

// Set text string.
void
PropertiesBase::SetTextString( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change text string.
		GDTEditor::ActionDataTextString actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setTextString( GDTEditor::g_wxStr2stdStr( a_strValue ) );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change text string.
		try
		{
			m_pCommandEngine->runCommand( ChangeTextString_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getTextString() ) );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				std::string strTextString = pObj->getTextString();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( strTextString != (*it)->getTextString() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
					SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( pObj->getTextString() ) );
			}
		}
	}
}

// Set text font.
void
PropertiesBase::SetTextFont( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change text font.
		GDTEditor::ActionDataTextFont actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		GDTEditor::Font_Family textFont = GDTEditor::default_font;
		if( a_strValue == _("Decorative") )
			textFont = GDTEditor::decorative_font;
		else if( a_strValue == _("Roman") )
			textFont = GDTEditor::roman_font;
		else if( a_strValue == _("Script") )
			textFont = GDTEditor::script_font;
		else if( a_strValue == _("Swiss") )
			textFont = GDTEditor::swiss_font;
		else if( a_strValue == _("Modern") )
			textFont = GDTEditor::modern_font;
		else if( a_strValue == _("Teletype") )
			textFont = GDTEditor::teletype_font;
		actionData.setTextFont( textFont );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change text font.
		try
		{
			m_pCommandEngine->runCommand( ChangeTextFont_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strFont = _("Default");

			switch( m_pCurrentObject->getTextFontFamily() )
			{
			case GDTEditor::decorative_font:
				strFont = _("Decorative");
				break;

			case GDTEditor::roman_font:
				strFont = _("Roman");
				break;

			case GDTEditor::script_font:
				strFont = _("Script");
				break;

			case GDTEditor::swiss_font:
				strFont = _("Swiss");
				break;

			case GDTEditor::modern_font:
				strFont = _("Modern");
				break;

			case GDTEditor::teletype_font:
				strFont = _("Teletype");
				break;

			default:
				break;
			}

			SetCellValue( a_iRowIndex, a_iColIndex, strFont );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				GDTEditor::Font_Family fontFamily = pObj->getTextFontFamily();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( fontFamily != (*it)->getTextFontFamily() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strFont = _("Default");

					switch( pObj->getTextFontFamily() )
					{
					case GDTEditor::decorative_font:
						strFont = _("Decorative");
						break;

					case GDTEditor::roman_font:
						strFont = _("Roman");
						break;

					case GDTEditor::script_font:
						strFont = _("Script");
						break;

					case GDTEditor::swiss_font:
						strFont = _("Swiss");
						break;

					case GDTEditor::modern_font:
						strFont = _("Modern");
						break;

					case GDTEditor::teletype_font:
						strFont = _("Teletype");
						break;

					default:
						break;
					}

					SetCellValue( a_iRowIndex, a_iColIndex, strFont );
				}
			}
		}
	}
}

// Set text points.
void
PropertiesBase::SetTextPoints( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change text font points.
		GDTEditor::ActionDataTextPoints actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		unsigned long ulTextPoints = 0;
		a_strValue.ToULong( &ulTextPoints );
		actionData.setPoints( (unsigned int)ulTextPoints );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change text font points.
		try
		{
			m_pCommandEngine->runCommand( ChangeTextPoints_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			wxString strPoints = GDT_EMPTY_WX_STRING;

			strPoints = wxString::Format( _("%d"), m_pCurrentObject->getTextFontPoints() );
			SetCellValue( a_iRowIndex, a_iColIndex, strPoints );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				unsigned int uiTextPoints = pObj->getTextFontPoints();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( uiTextPoints != (*it)->getTextFontPoints() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
				{
					wxString strPoints = GDT_EMPTY_WX_STRING;

					strPoints = wxString::Format( _("%d"), pObj->getTextFontPoints() );
					SetCellValue( a_iRowIndex, a_iColIndex, strPoints );
				}
			}
		}
	}
}

// Set tag.
void
PropertiesBase::SetTag( int a_iRowIndex, int a_iColIndex, bool a_bCallCommand, const wxString &a_strValue )
{
	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	if( a_bCallCommand )
	{
		// Get command engine.
		if( !m_pCommandEngine )
			return;

		// Get value and call command to change object tag data.
		GDTEditor::ActionDataTagData actionData;
		actionData.setWorkingArea( m_pWorkingArea );
		actionData.setTagData( GDTEditor::g_wxStr2stdStr( a_strValue ) );
		if( m_ObjType == controls_property_object )
			actionData.setFromPropCallChecker( true );
		else if( m_ObjType == global_property_object )
			actionData.setFromGloablPropCallChecker( true );
		if( m_pCurrentObject )
		{
			GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
			editableObjectsCont.push_back( m_pCurrentObject );
			actionData.setEditableObjectsContainer( editableObjectsCont );
			editableObjectsCont.clear();
		}
		else
		{
			actionData.setEditableObjectsContainer( m_ObjectsCont );
		}

		// Call command to change object tag data.
		try
		{
			m_pCommandEngine->runCommand( ChangeTag_Control_Command, &actionData );
		}
		catch( GDTEditor::ErrorProcessor er )
		{
		}
	}
	else
	{
		if( m_pCurrentObject )
		{
			SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( m_pCurrentObject->getTagData() ) );
		}
		else
		{
			if( !(m_ObjectsCont.empty()) )
			{
				bool bSetVal = true;
				GDTEditor::GDTEditableObject *pObj = *(m_ObjectsCont.begin());
				if( !pObj )
					return;
				std::string strTag = pObj->getTagData();
				GDTEditor::GDTEditableObjectsContIter_t it = m_ObjectsCont.begin();
				GDTEditor::GDTEditableObjectsContIter_t endIt = m_ObjectsCont.end();
				for( ; it != endIt; ++it )
				{
					if( !(*it) )
						continue;

					if( strTag != (*it)->getTagData() )
					{
						bSetVal = false;
						break;
					}
				}

				if( bSetVal )
					SetCellValue( a_iRowIndex, a_iColIndex, GDTEditor::g_stdStr2wxStr( pObj->getTagData() ) );
			}
		}
	}
}

// Intersect received editable data container with existing.
void
PropertiesBase::IntersectEditableDataContainers( const GDTEditor::EditableDataTypesCont_t &a_EditableDataTypeCont )
{
#ifdef NEW_EDIT_TYPE_CODE
	// Remove from properties editable types container types which are not included in received container.
	GDTEditor::EditableDataTypesContConstIter_t it = a_EditableDataTypeCont.begin();
	GDTEditor::EditableDataTypesContConstIter_t endIt = a_EditableDataTypeCont.end();
	for( ; it != endIt; ++it )
	{
		// Check name.
		if( a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_name ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::name_prop );
		}

		// Check x1, y1, x2 and y2.
		if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) !=
			a_EditableDataTypeCont.end()) ||
			(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) !=
			a_EditableDataTypeCont.end())/* ||
			(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) !=
			a_EditableDataTypeCont.end())*/ )
		{
			m_EditableDataTypeCont.erase( GDTEditor::x2_prop );
			m_EditableDataTypeCont.erase( GDTEditor::y2_prop );
		}
		else if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_no_size ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_start ) ==
				 a_EditableDataTypeCont.end()) )
		{
			m_EditableDataTypeCont.erase( GDTEditor::x1_prop );
			m_EditableDataTypeCont.erase( GDTEditor::y1_prop );
			m_EditableDataTypeCont.erase( GDTEditor::x2_prop );
			m_EditableDataTypeCont.erase( GDTEditor::y2_prop );
		}
		else if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) ==
				 a_EditableDataTypeCont.end()) &&
				 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_no_size ) ==
				 a_EditableDataTypeCont.end()) )
		{
			if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) )
			{
				m_EditableDataTypeCont.erase( GDTEditor::x2_prop );
				m_EditableDataTypeCont.erase( GDTEditor::y2_prop );
			}
		}

		// Remove x1 and x2 if control and element selected in same time.
//*
		if( !m_bControlCoordsExists )
		{
			if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) )
			{
				m_bControlCoordsExists = true;
			}
		}
		else
		{
			if( (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_no_size ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) )
			{
				m_EditableDataTypeCont.erase( GDTEditor::x1_prop );
				m_EditableDataTypeCont.erase( GDTEditor::y1_prop );
			}
		}

		if( !m_bElementCoordsExists )
		{
			if( (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_no_size ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) )
			{
				m_bElementCoordsExists = true;
			}
		}
		else
		{
			if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) !=
				a_EditableDataTypeCont.end()) ||
				(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) !=
				a_EditableDataTypeCont.end()) )
			{
				m_EditableDataTypeCont.erase( GDTEditor::x1_prop );
				m_EditableDataTypeCont.erase( GDTEditor::y1_prop );
			}
		}
//*/

		// Check width.
		if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size ) ==
			a_EditableDataTypeCont.end()) &&
			(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size_width ) ==
			a_EditableDataTypeCont.end()) &&
			(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) ==
			a_EditableDataTypeCont.end()) )
		{
			m_EditableDataTypeCont.erase( GDTEditor::width_prop );
		}

		// Check height.
		if( (a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size ) ==
			a_EditableDataTypeCont.end()) &&
			(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size_height ) ==
			a_EditableDataTypeCont.end()) &&
			(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) ==
			a_EditableDataTypeCont.end()) )
		{
			m_EditableDataTypeCont.erase( GDTEditor::height_prop );
		}

		// Check offset x.
		if( a_EditableDataTypeCont.find( GDTEditor::pic_edit_offx ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::offset_x_prop );
		}

		// Check offset y.
		if( a_EditableDataTypeCont.find( GDTEditor::pic_edit_offy ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::offset_y_prop );
		}

		// Check tool tip.
		if( a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_tooltip ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::tool_tip_prop );
		}

		// Check tool tip.
		if( a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_chars ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::chars_count_prop );
		}

		// Check simulate enums.
		if( a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_strings ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::simulate_enums_prop );
		}

		// Check custom state.
		if( a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_custom_state ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::custom_state_prop );
		}

		// Check visibility.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_visible ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::visible_prop );
		}

		// Check color.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_color ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::color_prop );
		}

		// Check line style.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_style ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::line_style_prop );
		}

		// Check line width.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_width ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::line_width_prop );
		}

		// Check filling.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_fill ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::fill_prop );
		}

		// Check text string.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_string ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::text_string_prop );
		}

		// Check text font family.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_family ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::text_font_prop );
		}

		// Check text font points.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_points ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::text_points_prop );
		}

		// Check tag.
		if( a_EditableDataTypeCont.find( GDTEditor::elem_edit_tag ) ==
			a_EditableDataTypeCont.end() )
		{
			m_EditableDataTypeCont.erase( GDTEditor::tag_prop );
		}
	}
#else
	GDTEditor::EditableDataTypesCont_t existsCont = m_EditableDataTypeCont;
	m_EditableDataTypeCont.clear();
	std::set_intersection( existsCont.begin(), existsCont.end(),
						   a_EditableDataTypeCont.begin(), a_EditableDataTypeCont.end(),
						   std::inserter( m_EditableDataTypeCont, m_EditableDataTypeCont.begin() ) );
	if( (existsCont.find( GDTEditor::cntrl_edit_coords_start ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_coords_start );
	}
	if( (existsCont.find( GDTEditor::cntrl_edit_coords ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_coords_start ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_coords_start );
	}
	if( (existsCont.find( GDTEditor::cntrl_edit_size_width ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_size_width );
	}
	if( (existsCont.find( GDTEditor::cntrl_edit_size ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size_width ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_size_width );
	}
	if( (existsCont.find( GDTEditor::cntrl_edit_size_height ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_size_height );
	}
	if( (existsCont.find( GDTEditor::cntrl_edit_size ) != existsCont.end()) &&
		(a_EditableDataTypeCont.find( GDTEditor::cntrl_edit_size_height ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::cntrl_edit_size_height );
	}
	if( (existsCont.find( GDTEditor::elem_edit_coords_start ) != existsCont.end()) &&
		((a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords ) != a_EditableDataTypeCont.end()) ||
		 (a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_no_size ) != a_EditableDataTypeCont.end())) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::elem_edit_coords_start );
	}
	if( ((existsCont.find( GDTEditor::elem_edit_coords ) != existsCont.end()) ||
		 (existsCont.find( GDTEditor::elem_edit_coords_no_size ) != existsCont.end())) &&
		(a_EditableDataTypeCont.find( GDTEditor::elem_edit_coords_start ) != a_EditableDataTypeCont.end()) )
	{
		m_EditableDataTypeCont.insert( GDTEditor::elem_edit_coords_start );
	}

	existsCont.clear();
#endif
}

#ifdef NEW_EDIT_TYPE_CODE
// Initialize editable data type container.
void
PropertiesBase::InitEditableDataTypeCont()
{
	m_bControlCoordsExists = false;
	m_bElementCoordsExists = false;

	for( int iPropType = GDTEditor::name_prop;
		 iPropType < GDTEditor::prop_type_count;
		 ++iPropType )
	{
		m_EditableDataTypeCont.insert( (GDTEditor::Editable_Property)iPropType );
	}
}

// Check if received editable data is included in existing data container.
bool
PropertiesBase::IsEditableDataTypeExists( GDTEditor::Editable_Property a_EditableDataType )
{
	return (m_EditableDataTypeCont.find( a_EditableDataType ) != m_EditableDataTypeCont.end());
}
#else
// Check if received editable data is included in existing data container.
bool
PropertiesBase::IsEditableDataTypeExists( GDTEditor::Editable_Data_Of_Controls a_EditableDataType )
{
	return (m_EditableDataTypeCont.find( a_EditableDataType ) != m_EditableDataTypeCont.end());
}
#endif

// Calls when edit control is hidden.
void
PropertiesBase::EditControlHidden()
{
}

// Call command to change coordinates or sizes.
void
PropertiesBase::ChangeCoordsOrSizes( const wxString &a_strValue, CoordsSizezType a_Type )
{
	if( !m_pWorkingArea )
		return;

	if( !m_pCurrentObject && m_ObjectsCont.empty() )
		return;

	// Convert string to integer.
	long lData = 0;
	a_strValue.ToLong( &lData );

	std::string strCommandName = "";

	// Initialize data for command.
	GDTEditor::ActionData actionData;
	switch( a_Type )
	{
	case x1_type:
		actionData.setStartPoint( GDTEditor::GDT_Edit_Point( (GDTEditor::GDT_EDIT_DOUBLE)lData, 0.0 ) );
		strCommandName = ChangeX1_Control_Command;
		break;

	case y1_type:
		actionData.setStartPoint( GDTEditor::GDT_Edit_Point( 0.0, (GDTEditor::GDT_EDIT_DOUBLE)lData ) );
		strCommandName = ChangeY1_Control_Command;
		break;

	case x2_type:
		actionData.setEndPoint( GDTEditor::GDT_Edit_Point( (GDTEditor::GDT_EDIT_DOUBLE)lData, 0.0 ) );
		strCommandName = ChangeX2_Control_Command;
		break;

	case y2_type:
		actionData.setEndPoint( GDTEditor::GDT_Edit_Point( 0.0, (GDTEditor::GDT_EDIT_DOUBLE)lData ) );
		strCommandName = ChangeY2_Control_Command;
		break;

	case width_type:
		actionData.setControlWidth( (GDTEditor::GDT_EDIT_DOUBLE)lData );
		strCommandName = ChangeWidth_Control_Command;
		break;

	case height_type:
		actionData.setControlHeight( (GDTEditor::GDT_EDIT_DOUBLE)lData );
		strCommandName = ChangeHeight_Control_Command;
		break;

	default:
		return;
	}
	actionData.setWorkingArea( m_pWorkingArea );
	if( m_pCurrentObject )
	{
		GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
		editableObjectsCont.push_back( m_pCurrentObject );
		actionData.setEditableObjectsContainer( editableObjectsCont );
		editableObjectsCont.clear();
	}
	else
	{
		actionData.setEditableObjectsContainer( m_ObjectsCont );
	}
	if( m_ObjType == controls_property_object )
		actionData.setFromPropCallChecker( true );
	else if( m_ObjType == global_property_object )
		actionData.setFromGloablPropCallChecker( true );

	// Call command to change object coordinate or size.
	try
	{
		m_pCommandEngine->runCommand( strCommandName, &actionData );
	}
	catch( GDTEditor::ErrorProcessor er )
	{
	}
}
