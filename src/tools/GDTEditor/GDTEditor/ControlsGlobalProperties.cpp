#include "ControlsGlobalProperties.h"
#include "GDTEditableCustomControl.h"
#include "GDTEditableDCElem.h"
#include "GDTEditableDCPicture.h"

// Constructor.
ControlsGlobalProperties::ControlsGlobalProperties( wxWindow *a_pParent, wxWindowID a_ID,
												    const wxPoint &a_Pos,
													const wxSize &a_Size,
													signed int a_Style )
: wxAuiNotebook( a_pParent, a_ID, a_Pos, a_Size, a_Style | wxAUI_NB_BOTTOM )
, m_pWorkingArea( GDT_NULL )
, m_pControlsProperties( GDT_NULL )
, m_pGraphicsProperties( GDT_NULL )
, m_pComponentsProperties( GDT_NULL )
, m_bCreateCustomMode( false )
{
/*
	Connect( wxEVT_MOVE, wxMoveEventHandler( ControlsGlobalProperties::OnMove ) );
*/
}

// Destructor.
ControlsGlobalProperties::~ControlsGlobalProperties()
{
/*
	Disconnect( wxEVT_MOVE, wxMoveEventHandler( ControlsGlobalProperties::OnMove ) );
*/
}

// Create column and set size.
void
ControlsGlobalProperties::Initialize()
{
	if( IsPropertiesExist() )
		return;

	try
	{
		m_pControlsProperties = new PropertiesGlobal( this, wxID_ANY, PropertiesGlobal::controls_prop );
		AddPage( m_pControlsProperties, _("Controls") );
		m_pGraphicsProperties = new PropertiesGlobal( this, wxID_ANY, PropertiesGlobal::graphics_prop );
		AddPage( m_pGraphicsProperties, _("Graphics") );
		m_pComponentsProperties = new PropertiesGlobal( this, wxID_ANY, PropertiesGlobal::components_prop );
		AddPage( m_pComponentsProperties, _("Components") );

		m_pControlsProperties->Initialize();
		m_pGraphicsProperties->Initialize();
		m_pComponentsProperties->Initialize();
	}
	catch( std::bad_alloc const& )
	{
	}
}

// Set working area.
void
ControlsGlobalProperties::SetWorkingArea( GDTEditor::WorkingAreaWindow *a_pWorkingArea )
{
	m_pWorkingArea = a_pWorkingArea;

	if( IsPropertiesExist() )
	{
		m_pControlsProperties->SetWorkingArea( m_pWorkingArea );
		m_pGraphicsProperties->SetWorkingArea( m_pWorkingArea );
		m_pComponentsProperties->SetWorkingArea( m_pWorkingArea );
	}
}

// Set editable controls from received container.
void
ControlsGlobalProperties::SetEditableControls( const GDTEditor::GDTEditableControlsCont_t &a_ObjectsCont )
{
	if( m_pControlsProperties )
		m_pControlsProperties->SetEditableControls( a_ObjectsCont );
}

// Set editable custom controls from received container.
void
ControlsGlobalProperties::SetEditableCustomControls( const GDTEditor::GDTEditableCustControlsCont_t &a_ObjectsCont )
{
	if( m_pControlsProperties )
		m_pControlsProperties->SetEditableCustomControls( a_ObjectsCont );
}

// Set editable DC elements from received container.
void
ControlsGlobalProperties::SetEditableDCElems( const GDTEditor::GDTEditableDCElemsCont_t &a_ObjectsCont )
{
	if( m_pGraphicsProperties )
		m_pGraphicsProperties->SetEditableDCElems( a_ObjectsCont );
}

// Set editable DC pictures from received container.
void
ControlsGlobalProperties::SetEditableDCPictures( const GDTEditor::GDTEditableDCPicturesCont_t &a_ObjectsCont )
{
	if( m_pComponentsProperties )
		m_pComponentsProperties->SetEditableDCPictures( a_ObjectsCont );
}

// Set editable objects from received container.
void
ControlsGlobalProperties::SetEditableObjects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont )
{
	// Separate objects by family type.
	GDTEditor::GDTEditableControlsCont_t controlsCont;
	GDTEditor::GDTEditableCustControlsCont_t custControlsCont;
	GDTEditor::GDTEditableDCElemsCont_t elementsCont;
	GDTEditor::GDTEditableDCPicturesCont_t picturesCont;

	GDTEditor::GDTEditableObjectsContConstIter_t it = a_ObjectsCont.begin();
	GDTEditor::GDTEditableObjectsContConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		switch( (*it)->getFamilyType() )
		{
		case GDTEditor::control_fam_type:
			controlsCont.push_back( static_cast<GDTEditor::GDTEditableControl*>( *it ) );
			break;

		case GDTEditor::cust_control_fam_type:
			custControlsCont.push_back( static_cast<GDTEditor::GDTEditableCustomControl*>( *it ) );
			break;

		case GDTEditor::dc_elem_fam_type:
			elementsCont.push_back( static_cast<GDTEditor::GDTEditableDCElem*>( *it ) );
			break;

		case GDTEditor::dc_picture_fam_type:
			picturesCont.push_back( static_cast<GDTEditor::GDTEditableDCPicture*>( *it ) );
			break;

		default:
			continue;
		}
	}

	// Set objects.
	if( !(controlsCont.empty()) )
		SetEditableControls( controlsCont );

	if( !(custControlsCont.empty()) )
		SetEditableCustomControls( custControlsCont );

	if( !(elementsCont.empty()) )
		SetEditableDCElems( elementsCont );

	if( !(picturesCont.empty()) )
		SetEditableDCPictures( picturesCont );

	controlsCont.clear();
	custControlsCont.clear();
	elementsCont.clear();
	picturesCont.clear();
}

// Set editable object.
void
ControlsGlobalProperties::SetEditableObject( GDTEditor::GDTEditableObject *a_pObject,
											 GDTEditor::Editable_Property a_PropType )
{
	if( !IsPropertiesExist() )
		return;

	GDTEditor::Control_Family_Type famType = a_pObject->getFamilyType();

	switch( famType )
	{
	case GDTEditor::control_fam_type:
	case GDTEditor::cust_control_fam_type:
		m_pControlsProperties->SetEditableObject( a_pObject, a_PropType );
		break;

	case GDTEditor::dc_elem_fam_type:
		m_pGraphicsProperties->SetEditableObject( a_pObject, a_PropType );
		break;

	case GDTEditor::dc_picture_fam_type:
		m_pComponentsProperties->SetEditableObject( a_pObject, a_PropType );
		break;

	default:
		break;
	}
}

// Delete all data.
void
ControlsGlobalProperties::DeleteAllData()
{
	if( !IsPropertiesExist() )
		return;

	m_pControlsProperties->DeleteAllData();
	m_pGraphicsProperties->DeleteAllData();
	m_pComponentsProperties->DeleteAllData();
}

// Delete data of received object.
void
ControlsGlobalProperties::DeleteDataOfObject( GDTEditor::GDTEditableObject *a_pObject )
{
	if( !IsPropertiesExist() )
		return;

	GDTEditor::Control_Family_Type famType = a_pObject->getFamilyType();

	switch( famType )
	{
	case GDTEditor::control_fam_type:
	case GDTEditor::cust_control_fam_type:
		m_pControlsProperties->DeleteDataOfObject( a_pObject );
		break;

	case GDTEditor::dc_elem_fam_type:
		m_pGraphicsProperties->DeleteDataOfObject( a_pObject );
		break;

	case GDTEditor::dc_picture_fam_type:
		m_pComponentsProperties->DeleteDataOfObject( a_pObject );
		break;

	default:
		break;
	}
}

// Select rows of corresponding objects.
void
ControlsGlobalProperties::SelectRowsOfObgects( const GDTEditor::GDTEditableObjectsCont_t &a_ObjectsCont,
											   bool a_bSelect )
{
	if( !IsPropertiesExist() )
		return;

	ClearSelectionFromAllProperties();

	// Separate container by family types.
	GDTEditor::GDTEditableObjectsCont_t controlsCont;
	GDTEditor::GDTEditableObjectsCont_t graphicsCont;
	GDTEditor::GDTEditableObjectsCont_t componentsCont;

	GDTEditor::GDTEditableObjectsContConstIter_t it = a_ObjectsCont.begin();
	GDTEditor::GDTEditableObjectsContConstIter_t endIt = a_ObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		switch( (*it)->getFamilyType() )
		{
		case GDTEditor::control_fam_type:
		case GDTEditor::cust_control_fam_type:
			controlsCont.push_back( *it );
			break;

		case GDTEditor::dc_elem_fam_type:
			graphicsCont.push_back( *it );
			break;

		case GDTEditor::dc_picture_fam_type:
			componentsCont.push_back( *it );
			break;

		default:
			continue;
		}
	}

	// Select rows for each type of property.
	if( !(controlsCont.empty()) )
		m_pControlsProperties->SelectRowsOfObgects( controlsCont, a_bSelect );

	if( !(graphicsCont.empty()) )
		m_pGraphicsProperties->SelectRowsOfObgects( graphicsCont, a_bSelect );

	if( !(componentsCont.empty()) )
		m_pComponentsProperties->SelectRowsOfObgects( componentsCont, a_bSelect );

	controlsCont.clear();
	graphicsCont.clear();
	componentsCont.clear();
}

// Clear selection from all properties.
void
ControlsGlobalProperties::ClearSelectionFromAllProperties()
{
	if( !IsPropertiesExist() )
		return;

	// Clear selection from all rows.
	m_pControlsProperties->ClearAllSelections();
	m_pGraphicsProperties->ClearAllSelections();
	m_pComponentsProperties->ClearAllSelections();
}

// Set in or out create custom controls or components mode.
void
ControlsGlobalProperties::SetInCreateCustomMode( bool a_bCreateCustomMode )
{
	m_bCreateCustomMode = a_bCreateCustomMode;

	if( m_bCreateCustomMode )
	{
		// Hide Controls and Components tabs in global properties.
		if( GetPageCount() == 3 )
		{
			SetSelection( 1 );
			RemovePage( 2 );
			RemovePage( 0 );
		}
	}
	else
	{
		// Show Controls and Components tabs in global properties.
		if( GetPageCount() == 1 )
		{
			InsertPage( 0, m_pControlsProperties, _("Controls") );
			InsertPage( 2, m_pComponentsProperties, _("Components") );
			SetSelection( 0 );
		}
	}
}

// Check if some of controls is null.
bool
ControlsGlobalProperties::IsPropertiesExist()
{
	return (m_pControlsProperties && m_pGraphicsProperties && m_pComponentsProperties);
}

/*
// Size event handler.
void
ControlsGlobalProperties::OnMove( wxMoveEvent &a_Event )
{
	a_Event.Skip();
}
*/
