#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableObject::GDTEditableObject()
: GDTEditableObjectGeometry()
, m_pControlRepres( GDT_NULL )
, m_pGDTEditingEngine( GDT_NULL )
, m_pWorkingAreaWindow( GDT_NULL )
, m_iID( 0 )
, m_strName( "" )
, m_strToolTip( "" )
, m_CharsCount( 0 )
, m_strSimulateEnums( "" )
, m_strSimulateEnumsForControls( "" )
, m_bIsVisible( true )
, m_strTextString( "" )
, m_strTagData( "" )
, m_ColorInrex( default_color_index )
, m_LineStyle( no_style )
, m_uiLineWidth( 1 )
, m_bFill( false )
, m_TextFontFam( default_font )
, m_uiTextFontPoints( TEXT_FONT_POINTS_DEFAULT_VALUE )
, m_bIsSubObject( false )
, m_iCountOfStates( 0 )
, m_iCurrentState( 0 )
, m_bIsSelected( false )
, m_bMovingMode( false )
, m_bResizingMode( false )
, m_bHighlightChecker( false )
, m_bAllowShiftPointOnCreateChecker( true )
{
}

// Copy constructor.
GDTEditableObject::GDTEditableObject( const GDTEditableObject &a_Obj )
: GDTEditableObjectGeometry( a_Obj )
, m_pControlRepres( GDT_NULL )
, m_pGDTEditingEngine( GDT_NULL )
, m_pWorkingAreaWindow( GDT_NULL )
, m_iID( 0 )
, m_strName( "" )
, m_strToolTip( "" )
, m_CharsCount( 0 )
, m_strSimulateEnums( "" )
, m_strSimulateEnumsForControls( "" )
, m_bIsVisible( true )
, m_strTextString( "" )
, m_strTagData( "" )
, m_ColorInrex( default_color_index )
, m_LineStyle( no_style )
, m_uiLineWidth( 1 )
, m_bFill( false )
, m_TextFontFam( default_font )
, m_uiTextFontPoints( TEXT_FONT_POINTS_DEFAULT_VALUE )
, m_bIsSubObject( false )
, m_iCountOfStates( 0 )
, m_iCurrentState( 0 )
, m_bIsSelected( false )
, m_bMovingMode( false )
, m_bResizingMode( false )
, m_bHighlightChecker( false )
, m_bAllowShiftPointOnCreateChecker( true )
{
	m_pControlRepres = a_Obj.m_pControlRepres;
	m_pGDTEditingEngine = a_Obj.m_pGDTEditingEngine;
	m_pWorkingAreaWindow = a_Obj.m_pWorkingAreaWindow;
	m_iID = a_Obj.m_iID;
	m_strName = a_Obj.m_strName;
	m_strToolTip = a_Obj.m_strToolTip;
	m_CharsCount = a_Obj.m_CharsCount;
	m_strSimulateEnums = a_Obj.m_strSimulateEnums;
	m_strSimulateEnumsForControls = a_Obj.m_strSimulateEnumsForControls;
	m_bIsVisible = a_Obj.m_bIsVisible;
	m_strTextString = a_Obj.m_strTextString;
	m_strTagData = a_Obj.m_strTagData;
	m_ColorInrex = a_Obj.m_ColorInrex;
	m_LineStyle = a_Obj.m_LineStyle;
	m_uiLineWidth = a_Obj.m_uiLineWidth;
	m_bFill = a_Obj.m_bFill;
	m_TextFontFam = a_Obj.m_TextFontFam;
	m_uiTextFontPoints = a_Obj.m_uiTextFontPoints;
	m_bIsSubObject = a_Obj.m_bIsSubObject;
	m_iCountOfStates = a_Obj.m_iCountOfStates;
	m_iCurrentState = a_Obj.m_iCurrentState;
	m_bIsSelected = false; // a_Obj.m_bIsSelected;
	m_bMovingMode = false; // a_Obj.m_bMovingMode;
	m_bResizingMode = false; // a_Obj.m_bResizingMode;
	m_bHighlightChecker = false; // a_Obj.m_bHighlightChecker;
	m_bAllowShiftPointOnCreateChecker = a_Obj.m_bAllowShiftPointOnCreateChecker;
}

// Virtual destructor (the base implementation should be in the child class).
GDTEditableObject::~GDTEditableObject()
{
	// Do not delete control representation: the same pointer used by GUI controls.
}

// Assignment operator.
GDTEditableObject&
GDTEditableObject::operator=( const GDTEditableObject &a_Obj )
{
	GDTEditableObjectGeometry::operator=( a_Obj );

	m_pControlRepres = a_Obj.m_pControlRepres;
	m_pGDTEditingEngine = a_Obj.m_pGDTEditingEngine;
	m_pWorkingAreaWindow = a_Obj.m_pWorkingAreaWindow;
	m_iID = a_Obj.m_iID;
	m_strName = a_Obj.m_strName;
	m_strToolTip = a_Obj.m_strToolTip;
	m_CharsCount = a_Obj.m_CharsCount;
	m_strSimulateEnums = a_Obj.m_strSimulateEnums;
	m_strSimulateEnumsForControls = a_Obj.m_strSimulateEnumsForControls;
	m_bIsVisible = a_Obj.m_bIsVisible;
	m_strTextString = a_Obj.m_strTextString;
	m_strTagData = a_Obj.m_strTagData;
	m_ColorInrex = a_Obj.m_ColorInrex;
	m_LineStyle = a_Obj.m_LineStyle;
	m_uiLineWidth = a_Obj.m_uiLineWidth;
	m_bFill = a_Obj.m_bFill;
	m_TextFontFam = a_Obj.m_TextFontFam;
	m_uiTextFontPoints = a_Obj.m_uiTextFontPoints;
	m_bIsSubObject = a_Obj.m_bIsSubObject;
	m_iCountOfStates = a_Obj.m_iCountOfStates;
	m_iCurrentState = a_Obj.m_iCurrentState;
	m_bIsSelected = false; // a_Obj.m_bIsSelected;
	m_bMovingMode = false; // a_Obj.m_bMovingMode;
	m_bResizingMode = false; // a_Obj.m_bResizingMode;
	m_bHighlightChecker = false; // a_Obj.m_bHighlightChecker;
	m_bAllowShiftPointOnCreateChecker = a_Obj.m_bAllowShiftPointOnCreateChecker;

	return *this;
}

// Set control representation object.
// The new object should be created based on received data.
void
GDTEditableObject::setControlRepresentationObj( const GDTEditableControlRepresentation *a_pControlRepres )
{
	m_pControlRepres = const_cast<GDTEditableControlRepresentation*>( a_pControlRepres );

	// Load elements from representation data.
	if( m_pControlRepres && m_pControlRepres->getAdditionalDataChecker() )
		loadFromRepData();
}

// Returns control representation object.
const GDTEditableControlRepresentation*
GDTEditableObject::getControlRepresentationObj() const
{
	return m_pControlRepres;
}

// Set GDT editing engine.
void
GDTEditableObject::setGDTEditingEngine( GDTEditingEngine *a_pGDTEditingEngine )
{
	m_pGDTEditingEngine = a_pGDTEditingEngine;
}

// Set parent for object.
void
GDTEditableObject::setWorkingAreWindow( WorkingAreaWindow *a_pWorkingAreaWindow )
{
	m_pWorkingAreaWindow = a_pWorkingAreaWindow;
}

// Returns control family type.
Control_Family_Type
GDTEditableObject::getFamilyType() const
{
	if( m_pControlRepres )
		return m_pControlRepres->getFamilyType();

	return no_fam_type;
}

// Returns type.
std::string
GDTEditableObject::getType() const
{
	if( m_pControlRepres )
		return m_pControlRepres->getType();

	return "";
}

// For editable data types.
EditableDataTypesCont_t
GDTEditableObject::getEditableDataTypes() const
{
	if( m_pControlRepres )
		return m_pControlRepres->getEditableDataTypes();

	EditableDataTypesCont_t typesEmptyCont;
	return typesEmptyCont;
}

bool
GDTEditableObject::isEditableDataTypeSupported( Editable_Data_Of_Controls a_EditDataType ) const
{
	if( m_pControlRepres )
		return m_pControlRepres->isEditableDataTypeSupported( a_EditDataType );

	return false;
}

// Functions to set and get unique ID.
void
GDTEditableObject::setID( GDT_EDIT_INT a_iID )
{
	m_iID = a_iID;
}

// For name.
void
GDTEditableObject::setName( const std::string &a_strName )
{
	m_strName = a_strName;
}

const std::string&
GDTEditableObject::getName() const
{
	return m_strName;
}

// Manipulate with moving mode.
void
GDTEditableObject::setMovingMode( bool a_bMovingMode )
{
	m_bMovingMode = a_bMovingMode;
}

// Manipulate with resizing mode.
void
GDTEditableObject::setResizingMode( bool a_bResizingMode )
{
	m_bResizingMode = a_bResizingMode;
}

// Manipulate with resizing mode.
void
GDTEditableObject::setHighlightChecker( bool a_bHighlightChecker )
{
	m_bHighlightChecker = a_bHighlightChecker;
}

bool
GDTEditableObject::isSubObject() const
{
	return m_bIsSubObject;
}

// For custom states count.
void
GDTEditableObject::setCustomStatesCount( int a_iCountOfStates )
{
	m_iCountOfStates = a_iCountOfStates;
}

int
GDTEditableObject::getCustomStatesCount() const
{
	return m_iCountOfStates;
}

// For custom state.
void
GDTEditableObject::setCustomState( int a_iCurrentState )
{
	if( (a_iCurrentState >= 0) && (a_iCurrentState < m_iCountOfStates) )
		m_iCurrentState = a_iCurrentState;
	else
		m_iCurrentState = 0;
}

int
GDTEditableObject::getCustomState() const
{
	return m_iCurrentState;
}

bool
GDTEditableObject::getAllowShiftPointOnCreateChecker() const
{
	return m_bAllowShiftPointOnCreateChecker;
}

// Set data from string.
// In error case should throw IncorrectDataStringExpt exception.
void
GDTEditableObject::setDataFromString( const std::string &/*a_strDataString*/,
									  const GDT_Edit_Point &/*a_ShiftPoint*/ )
{
}

// Set data to string.
std::string
GDTEditableObject::setDataInString( const std::string &/*a_strSpacing*/,
								    bool /*a_bFromCopyCut*/,
								    const GDT_Edit_Point &/*a_ShiftPoint*/ )
{
	return "";
}

// Draw GDT control.
void
GDTEditableObject::draw( wxDC &a_DrawingDC, bool /*a_bSelected*/, const GDT_Edit_Point &/*a_ShiftPoint*/ ) const
{
	// For highlighting.
	if( m_bHighlightChecker && !m_bIsSubObject &&
		!m_bMovingMode && !m_bResizingMode )
	{
		// Save brush and pen of current drawing dc.
		wxBrush oldBrush = a_DrawingDC.GetBrush();
		wxPen oldPen = a_DrawingDC.GetPen();

		// Set brush to draw selected vertexes.
		a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
		a_DrawingDC.SetPen( wxPen( wxColor( 0, 200, 0 ) ) );

		// Get object's coordinates.
		GDT_Edit_Point startPoint = m_StartCoords - SELECTION_MARGIN;
		GDT_Edit_Point endPoint = m_EndCoords + SELECTION_MARGIN;

		// Draw highlighting rectangle.
		a_DrawingDC.DrawRectangle( g_roundToInt( startPoint.x() ), g_roundToInt( startPoint.y() ),
								   g_roundToInt( fabs(endPoint.x() - startPoint.x()) ),
								   g_roundToInt( fabs(endPoint.y() - startPoint.y()) ) );

		// Restore brush and pen after drawing.
		a_DrawingDC.SetBrush( oldBrush );
		a_DrawingDC.SetPen( oldPen );
	}
	// For selection.
	else if( m_bIsSelected && !m_bIsSubObject &&
			 !m_bMovingMode && !m_bResizingMode )
	{
		bool bDrawVertexes = (m_pWorkingAreaWindow && (m_pWorkingAreaWindow->getSelectedCount() == 1));

		// Change color of selection.
		wxColor selColor( selected_red, selected_green, selected_blue );

		// Save brush and pen of current drawing dc.
		wxBrush oldBrush = a_DrawingDC.GetBrush();
		wxPen oldPen = a_DrawingDC.GetPen();

		// Set brush to draw selected vertexes.
		a_DrawingDC.SetBrush( wxBrush( selColor, wxSOLID ) );
		a_DrawingDC.SetPen( wxPen( selColor, 1, wxSOLID ) );

		// Shift point is not needed for selection drawing.
		if( m_bRectangularShapeChecker || m_bConstantSizeChecker )
		{
			GDT_Edit_Point startCoords = m_StartCoords;
			GDT_Edit_Point endCoords = m_EndCoords;
			if( getFamilyType() == control_fam_type )
				endCoords -= 1;

			// TODO: Strange code to synchronize size with old project.
			// Get type of object.
			std::string strType = getType();
			if( (strType == Cntrl_Type_PushButton) ||
				(strType == Cntrl_Type_Choice) ||
				(strType == Cntrl_Type_ComboBox) ||
				(strType == Cntrl_Type_Text) )
			{
				startCoords += OLD_MARGIN_SIZE;
				endCoords -= OLD_MARGIN_SIZE;
			}
			else if( strType == Cntrl_Type_Label )
			{
				endCoords += OLD_MARGIN_SIZE;
			}
			else if( strType == Cntrl_Type_SpinText )
			{
				startCoords.x() += OLD_MARGIN_SIZE;
				endCoords.x() -= OLD_MARGIN_SIZE;
			}
			else if( strType == Elem_Type_Text )
			{
				endCoords.y() += ELEM_TEXT_DRAWING_APPROXIMATION;
			}
			// End TODO:

			// Do not remove.
			// GDT_Edit_Point startPoint = m_StartCoords - SELECTION_MARGIN;
			// GDT_Edit_Point endPoint = m_EndCoords + SELECTION_MARGIN;
			GDT_Edit_Point startPoint = startCoords - SELECTION_MARGIN;
			GDT_Edit_Point endPoint = endCoords + SELECTION_MARGIN;
			// Prepare object coordinates.
			GDT_Edit_Point topLeft = startPoint;
			GDT_Edit_Point topRight = GDT_Edit_Point( endPoint.x(), startPoint.y() );
			GDT_Edit_Point bottomRight = endPoint;
			GDT_Edit_Point bottomLeft = GDT_Edit_Point( startPoint.x(), endPoint.y() );

			// Draw selection for rectangle.
			if( !m_bConstantSizeChecker && bDrawVertexes )
			{
				a_DrawingDC.DrawRectangle( g_roundToInt( topLeft.x() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( topLeft.y() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );

				a_DrawingDC.DrawRectangle( g_roundToInt( topRight.x() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( topRight.y() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );

				a_DrawingDC.DrawRectangle( g_roundToInt( bottomRight.x() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( bottomRight.y() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );

				a_DrawingDC.DrawRectangle( g_roundToInt( bottomLeft.x() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( bottomLeft.y() - SELECTED_VERTEX_MARGIN ),
										   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );
			}

			a_DrawingDC.DrawLine( g_roundToInt( topLeft.x() ), g_roundToInt( topLeft.y() ),
								  g_roundToInt( topRight.x() ), g_roundToInt( topRight.y() ) );

			a_DrawingDC.DrawLine( g_roundToInt( topRight.x() ), g_roundToInt( topRight.y() ),
								  g_roundToInt( bottomRight.x() ), g_roundToInt( bottomRight.y() ) );


			a_DrawingDC.DrawLine( g_roundToInt( bottomRight.x() ), g_roundToInt( bottomRight.y() ),
								  g_roundToInt( bottomLeft.x() ), g_roundToInt( bottomLeft.y() ) );


			a_DrawingDC.DrawLine( g_roundToInt( bottomLeft.x() ), g_roundToInt( bottomLeft.y() ),
								  g_roundToInt( topLeft.x() ), g_roundToInt( topLeft.y() ) );
		}
		else if( bDrawVertexes )
		{
			// Draw selection for line.
			a_DrawingDC.DrawRectangle( g_roundToInt( m_StartCoords.x() - SELECTED_VERTEX_MARGIN ),
									   g_roundToInt( m_StartCoords.y() - SELECTED_VERTEX_MARGIN ),
									   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );

			a_DrawingDC.DrawRectangle( g_roundToInt( m_EndCoords.x() - SELECTED_VERTEX_MARGIN ),
									   g_roundToInt( m_EndCoords.y() - SELECTED_VERTEX_MARGIN ),
									   g_roundToInt( SELECTED_VERTEX_SIZE ), g_roundToInt( SELECTED_VERTEX_SIZE ) );
		}

		// Restore brush and pen after drawing.
		a_DrawingDC.SetBrush( oldBrush );
		a_DrawingDC.SetPen( oldPen );
	}
}

// Function to return object.
const wxControl*
GDTEditableObject::getObject() const
{
	return GDT_NULL;
}

// Function to create object which should represent control.
wxControl*
GDTEditableObject::createObject()
{
	return GDT_NULL;
}

// Update view after initializing.
void
GDTEditableObject::updateWorkingArea()
{
	if( m_pWorkingAreaWindow )
		m_pWorkingAreaWindow->RefreshRect( g_getRectangleByPoints( m_StartCoords, m_EndCoords, UPDATE_OFFSET ) );
}

// Prepare object to work.
void
GDTEditableObject::prepareObject()
{
}

// Restore object before destroying.
void
GDTEditableObject::restoreObject()
{
}

// Functions to work with editing object existing state.
void
GDTEditableObject::createEditingObject()
{
}

void
GDTEditableObject::destroyEditingObject()
{
}

// For tool tip.
void
GDTEditableObject::setToolTip( const std::string &a_strToolTip )
{
	m_strToolTip = a_strToolTip;
}

const std::string&
GDTEditableObject::getToolTip() const
{
	return m_strToolTip;
}

// For chars count.
void
GDTEditableObject::setCharsCount( GDT_EDIT_INT a_CharsCount )
{
	m_CharsCount = a_CharsCount;
}

GDT_EDIT_INT
GDTEditableObject::getCharsCount() const
{
	return m_CharsCount;
}

// For simulate enums.
void
GDTEditableObject::setSimulateEnumes( const std::string &a_strSimulateEnums )
{
	m_strSimulateEnums = a_strSimulateEnums;

	// Set simulate enums for controls.
	setSimulateEnumesForControls();
}

const std::string&
GDTEditableObject::getSimulateEnumes() const
{
	return m_strSimulateEnums;
}

// For visibility.
void
GDTEditableObject::setVisible( bool a_bIsVisible )
{
	m_bIsVisible = a_bIsVisible;

/*
	// Deselect object if visibility was removed.
	if( !m_bIsVisible && m_pWorkingAreaWindow && isSelected() )
	{
		// Get command engine.
		CommandEngine *pCommandEngine = m_pWorkingAreaWindow->GetCommandEngine();
		if( !pCommandEngine )
			return;

		// Deselect all objects.
		ActionData actionData;
		actionData.setWorkingArea( m_pWorkingAreaWindow );
		GDTEditor::GDTEditableObjectsCont_t editableObjectsCont;
		editableObjectsCont.push_back( this );
		actionData.setEditableObjectsContainer( editableObjectsCont );
		editableObjectsCont.clear();
		try
		{
			pCommandEngine->runCommand( Deselect_Control_Command, &actionData );
		}
		catch( ErrorProcessor er )
		{
		}
	}
*/
}

bool
GDTEditableObject::isVisible() const
{
	return m_bIsVisible;
}

// For text string.
void
GDTEditableObject::setTextString( const std::string &a_strTextString )
{
	m_strTextString = a_strTextString;
}

const std::string&
GDTEditableObject::getTextString() const
{
	return m_strTextString;
}

// For tag data.
void
GDTEditableObject::setTagData( const std::string &a_strTagData )
{
	m_strTagData = a_strTagData;
}

const std::string&
GDTEditableObject::getTagData() const
{
	return m_strTagData;
}

// For color.
void
GDTEditableObject::setColorIndex( Color_Index a_ColorInrex )
{
	m_ColorInrex = a_ColorInrex;
}

Color_Index
GDTEditableObject::getColorIndex() const
{
	return m_ColorInrex;
}

// For line style.
void
GDTEditableObject::setLineStyle( Line_Style a_LineStyle )
{
	m_LineStyle = a_LineStyle;
}

Line_Style
GDTEditableObject::getLineStyle() const
{
	return m_LineStyle;
}

// For line width.
void
GDTEditableObject::setLineWidth( unsigned int a_uiLineWidth )
{
	m_uiLineWidth = a_uiLineWidth;
}

unsigned int
GDTEditableObject::getLineWidth() const
{
	return m_uiLineWidth;
}

// For filling checker.
void
GDTEditableObject::setFillingChecker( bool a_bFill )
{
	m_bFill = a_bFill;
}

bool
GDTEditableObject::getFillingChecker() const
{
	return m_bFill;
}

// For text font.
void
GDTEditableObject::setTextFontFamily( Font_Family a_TextFontFam )
{
	m_TextFontFam = a_TextFontFam;
}

Font_Family
GDTEditableObject::getTextFontFamily() const
{
	return m_TextFontFam;
}

// For font points.
void
GDTEditableObject::setTextFontPoints( unsigned int a_uiTextFontPoints )
{
	m_uiTextFontPoints = a_uiTextFontPoints;
}

unsigned int
GDTEditableObject::getTextFontPoints() const
{
	return m_uiTextFontPoints;
}

// Function to set cursor on control.
void
GDTEditableObject::setCursor( const wxCursor &/*a_Cursor*/ )
{
}

// Functions to manipulate with selection checker.
void
GDTEditableObject::select( bool a_bIsSelected )
{
	m_bIsSelected = a_bIsSelected;

	if( m_bIsSubObject )
		m_bIsSelected = false;
}

bool
GDTEditableObject::isSelected() const
{
	return m_bIsSelected;
}

// Get selected rect.
void
GDTEditableObject::getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const
{
	GDTEditableObjectGeometry::getSelectedRect( a_StartPoint, a_EndPoint );

	// TODO: Strange code to synchronize size with old project.
	// Get type of object.
	std::string strType = getType();
	if( (strType == Cntrl_Type_PushButton) ||
		(strType == Cntrl_Type_Choice) ||
		(strType == Cntrl_Type_ComboBox) ||
		(strType == Cntrl_Type_Text) )
	{
		a_StartPoint += OLD_MARGIN_SIZE;
		a_EndPoint -= OLD_MARGIN_SIZE;
	}
	else if( strType == Cntrl_Type_Label )
	{
		a_StartPoint += OLD_MARGIN_SIZE;
	}
	else if( strType == Cntrl_Type_SpinText )
	{
		a_StartPoint.x() += OLD_MARGIN_SIZE;
		a_EndPoint.x() -= OLD_MARGIN_SIZE;
	}
	// End TODO:
}

// Load elements from representation data.
void
GDTEditableObject::loadFromRepData()
{
}

// Set simulate enums for controls.
void
GDTEditableObject::setSimulateEnumesForControls()
{
	// Remove assigned values from simulation enums.
	m_strSimulateEnumsForControls = m_strSimulateEnums;
	g_removeSubStringFromString( m_strSimulateEnumsForControls, '=', ',' );
}

} // namespace GDTEditor
