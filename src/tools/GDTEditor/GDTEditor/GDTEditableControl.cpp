#include "GDTEditableControl.h"
#include "WorkingAreaWindow.h"

#include <sstream>

namespace GDTEditor
{

// Default constructor.
GDTEditableControl::GDTEditableControl()
: GDTEditableObject()
, m_pObject( GDT_NULL )
, m_bControlInEditMode( false )
, m_bCheckPointOverControl( false )
, m_CheckAreaStartCoords( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD )
, m_CheckAreaEndCoords( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD )
{
	m_bHasObject = true;
	m_bRectangularShapeChecker = true;
}

// Copy constructor.
GDTEditableControl::GDTEditableControl( const GDTEditableControl &a_Obj )
: GDTEditableObject( a_Obj )
, m_pObject( GDT_NULL )
{
	m_DefaultCursor = a_Obj.m_DefaultCursor;
	try
	{
		m_pObject = createObject();
	}
	catch( ErrorProcessor er )
	{
	}

	m_bControlInEditMode = a_Obj.m_bControlInEditMode;
	m_bCheckPointOverControl = a_Obj.m_bCheckPointOverControl;
	m_CheckAreaStartCoords = a_Obj.m_CheckAreaStartCoords;
	m_CheckAreaEndCoords = a_Obj.m_CheckAreaEndCoords;
}

// Virtual destructor (the base implementation should be in the child class).
GDTEditableControl::~GDTEditableControl()
{
	restoreObject();
	delete m_pObject;
	m_pObject = GDT_NULL;
}

// Assignment operator.
GDTEditableControl&
GDTEditableControl::operator=( const GDTEditableControl &a_Obj )
{
	if(this == &a_Obj)
		return *this;
	GDTEditableObject::operator=( a_Obj );

	m_DefaultCursor = a_Obj.m_DefaultCursor;
	delete m_pObject;
	m_pObject = GDT_NULL;
	try
	{
		m_pObject = createObject();
	}
	catch( ErrorProcessor er )
	{
	}

	return *this;
}

// Manipulate with resizing mode.
void
GDTEditableControl::setResizingMode( bool a_bResizingMode )
{
	GDTEditableObject::setResizingMode( a_bResizingMode );

	if( m_pObject )
		m_bResizingMode ? m_pObject->Hide() : m_pObject->Show();
}

// For coordinates.
void
GDTEditableControl::setStartCoords( const GDT_Edit_Point &a_StartCoords )
{
	GDTEditableObjectGeometry::setStartCoords( a_StartCoords );
	updateObject();
}

void
GDTEditableControl::setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY )
{
	GDTEditableObjectGeometry::setStartCoords( a_StartCoordX, a_StartCoordY );
	updateObject();
}

void
GDTEditableControl::setX1( GDT_EDIT_DOUBLE a_X1 )
{
	GDTEditableObjectGeometry::setX1( a_X1 );
	updateObject();
}

void
GDTEditableControl::setY1( GDT_EDIT_DOUBLE a_Y1 )
{
	GDTEditableObjectGeometry::setY1( a_Y1 );
	updateObject();
}

void
GDTEditableControl::setEndCoords( const GDT_Edit_Point &a_EndCoords )
{
	GDTEditableObjectGeometry::setEndCoords( a_EndCoords );
	updateObject();
}

void
GDTEditableControl::setEndCoords( GDT_EDIT_DOUBLE a_EndCoordX, GDT_EDIT_DOUBLE a_EndCoordY )
{
	GDTEditableObjectGeometry::setEndCoords( a_EndCoordX, a_EndCoordY );
	updateObject();
}

void
GDTEditableControl::setX2( GDT_EDIT_DOUBLE a_X2 )
{
	GDTEditableObjectGeometry::setX2( a_X2 );
	updateObject();
}

void
GDTEditableControl::setY2( GDT_EDIT_DOUBLE a_Y2 )
{
	GDTEditableObjectGeometry::setY2( a_Y2 );
	updateObject();
}

// For size.
void
GDTEditableControl::setWidth( GDT_EDIT_DOUBLE a_Width )
{
	GDTEditableObjectGeometry::setWidth( a_Width );
	updateObject();
}

void
GDTEditableControl::setHeight( GDT_EDIT_DOUBLE a_Height )
{
	GDTEditableObjectGeometry::setHeight( a_Height );
	updateObject();
}

// Set data from string.
// In error case should throw IncorrectDataStringExpt exception.
void
GDTEditableControl::setDataFromString( const std::string &a_strDataString,
									   const GDT_Edit_Point &a_ShiftPoint )
{
	// Check if shift point must be used.
	bool bUseShiftPoint = (a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 )) ? true : false;

	std::string strData;
	int iNumeric;
	GDT_Edit_Point coordPoint;

	// Get and set name.
	g_getSubString( a_strDataString, Open_Cntrl_Name, Close_Cntrl_Name, 0, strData );
	if( !(strData.empty()) )
		setName( strData );

	// Get and set x1.
	g_getSubString( a_strDataString, Open_Cntrl_X1, Close_Cntrl_X1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			coordPoint.x() = iNumeric;

		// Set offset.
		if( bUseShiftPoint )
			coordPoint.x() += a_ShiftPoint.x();
	}

	// Get and set y1.
	g_getSubString( a_strDataString, Open_Cntrl_Y1, Close_Cntrl_Y1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			coordPoint.y() = iNumeric;

		// Set offset.
		if( bUseShiftPoint )
			coordPoint.y() += a_ShiftPoint.y();
	}

	// Set start coordinates.
	setStartCoords( coordPoint );

	if( !m_bConstantSizeChecker || m_bChangeableHeightChecker || m_bChangeableWidthChecker )
	{
		// Get and set x2.
		g_getSubString( a_strDataString, Open_Cntrl_X2, Close_Cntrl_X2, 0, strData );
		if( !(strData.empty()) )
		{
			std::istringstream inpStream( strData );
			if( inpStream >> iNumeric )
				coordPoint.x() = m_StartCoords.x() + iNumeric;
		}

		// Get and set y2.
		g_getSubString( a_strDataString, Open_Cntrl_Y2, Close_Cntrl_Y2, 0, strData );
		if( !(strData.empty()) )
		{
			std::istringstream inpStream( strData );
			if( inpStream >> iNumeric )
				coordPoint.y() = m_StartCoords.y() + iNumeric;
		}

		// Set end coordinates.
		setEndCoords( coordPoint );
	}

	// Get and set tool tip data.
	g_getSubString( a_strDataString, Open_Cntrl_ToolTip, Close_Cntrl_ToolTip, 0, strData );
	if( !(strData.empty()) )
		m_strToolTip = strData;

	// Get and set chars count.
	g_getSubString( a_strDataString, Open_Cntrl_Chars, Close_Cntrl_Chars, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			m_CharsCount = iNumeric;
	}

	// Get and set simulation enums.
	g_getSubString( a_strDataString, Open_Cntrl_Simulate_Enums, Close_Cntrl_Simulate_Enums, 0, strData );
	if( !(strData.empty()) )
	{
		m_strSimulateEnums = strData;
		if( (getType() == Cntrl_Type_SpinText) ||
			(getType() == Cntrl_Type_List) ||
			(getType() == Cntrl_Type_Plot) )
		{
			setSimulateEnumes( m_strSimulateEnums );
		}
		else
		{
			// Set simulate enums for controls.
			setSimulateEnumesForControls();
		}
	}

	// Update object.
	updateObject();
}

// Set data to string.
std::string
GDTEditableControl::setDataInString( const std::string &a_strSpacing,
									 bool /*a_bFromCopyCut*/,
									 const GDT_Edit_Point &/*a_ShiftPoint*/ )
{
	std::stringstream sstrFileData;
	std::string strCurSpacing = a_strSpacing + Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open control.
	sstrFileData << strCurSpacing << Open_Control_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set name in data string.
	if( !m_strName.empty() )
		sstrFileData << strCurSpacing << Open_Cntrl_Name << m_strName << Close_Cntrl_Name << std::endl;

	std::string strType = getType();

	// Set type in data string.
	if( strType == Cntrl_Type_Text )
		strType = Cntrl_Type_Text_From_File_Data;
	sstrFileData << strCurSpacing << Open_Cntrl_Type << strType << Close_Cntrl_Type << std::endl;

	// Set coordinates.
	sstrFileData << strCurSpacing;
	sstrFileData << Open_Cntrl_X1 << g_roundToInt( m_StartCoords.x() ) << Close_Cntrl_X1 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_Y1 << g_roundToInt( m_StartCoords.y() ) << Close_Cntrl_Y1 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_X2 << g_roundToInt( fabs( m_EndCoords.x() - m_StartCoords.x() ) ) << Close_Cntrl_X2 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Cntrl_Y2 << g_roundToInt( fabs( m_EndCoords.y() - m_StartCoords.y() ) ) << Close_Cntrl_Y2 << std::endl;

	// Set tool tip data.
	if( !m_strToolTip.empty() )
		sstrFileData << strCurSpacing << Open_Cntrl_ToolTip << m_strToolTip << Close_Cntrl_ToolTip << std::endl;

	// Set chars count.
	if( m_CharsCount != 0 )
		sstrFileData << strCurSpacing << Open_Cntrl_Chars << m_CharsCount << Close_Cntrl_Chars << std::endl;

	// Set simulation enums.
	if( !m_strSimulateEnums.empty() )
		sstrFileData << strCurSpacing << Open_Cntrl_Simulate_Enums << m_strSimulateEnums << Close_Cntrl_Simulate_Enums << std::endl;

	// Close control.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Control_Group << std::endl;

	return sstrFileData.str();
}

// Draw GDT control.
void
GDTEditableControl::draw( wxDC &a_DrawingDC,  bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
	GDTEditableObject::draw( a_DrawingDC, a_bSelected );
}

// Function to return object.
const wxControl*
GDTEditableControl::getObject() const
{
	return m_pObject;
}

// Function to create object which should represent control.
wxControl*
GDTEditableControl::createObject()
{
	return GDT_NULL;
}

// Update object parameters after loading.
void
GDTEditableControl::updateObject()
{
	if( !m_pObject )
		return;

	// Set new sizes.
	wxPoint startPoint = m_StartCoords;
	wxPoint endPoint = m_EndCoords;
	// Convert control coordinates to client area.
	if( m_pWorkingAreaWindow )
	{
		m_pWorkingAreaWindow->CalcScrolledPosition( startPoint.x, startPoint.y, &startPoint.x, &startPoint.y );
		m_pWorkingAreaWindow->CalcScrolledPosition( endPoint.x, endPoint.y, &endPoint.x, &endPoint.y );
	}

	// TODO: Strange code to synchronize size with old project.
	// Get type of object.
	std::string strType = getType();
	if( (strType == Cntrl_Type_PushButton) ||
		(strType == Cntrl_Type_Choice) ||
		(strType == Cntrl_Type_ComboBox) ||
		(strType == Cntrl_Type_Text) )
	{
		startPoint += wxSize( OLD_MARGIN_SIZE, OLD_MARGIN_SIZE );
		endPoint -= wxSize( OLD_MARGIN_SIZE, OLD_MARGIN_SIZE );
	}
	else if( strType == Cntrl_Type_Label )
	{
		endPoint += wxSize( OLD_MARGIN_SIZE, OLD_MARGIN_SIZE );
	}
	else if( strType == Cntrl_Type_SpinText )
	{
		startPoint.x += OLD_MARGIN_SIZE;
		endPoint.x -= OLD_MARGIN_SIZE;
	}
	// End TODO:

	m_pObject->SetSize( startPoint.x, startPoint.y,
						abs( endPoint.x - startPoint.x ),
						abs( endPoint.y - startPoint.y ) );

	// Reset checking area coordinates.
	resetCheckingAreaCoords();
}

// Prepare object to work.
void
GDTEditableControl::prepareObject()
{
}

// Restore object before destroying.
void
GDTEditableControl::restoreObject()
{
}

// Function to set or reset from control in control edit mode.
void
GDTEditableControl::setControlEditMode( bool /*a_bSet*/, const GDT_Edit_Point &/*a_Point*/ )
{
}

// Returns true if control in edit mode.
bool
GDTEditableControl::isControlInEditMode() const
{
	return m_bControlInEditMode;
}

// Check if given coordinates over control checking area.
bool
GDTEditableControl::isPointOverCeckingArea( const GDT_Edit_Point &a_Point ) const
{
	if( !m_bCheckPointOverControl )
		return false;

	if( (m_CheckAreaStartCoords.x() <= a_Point.x()) &&
		(m_CheckAreaEndCoords.x() >= a_Point.x()) &&
		(m_CheckAreaStartCoords.y() <= a_Point.y()) &&
		(m_CheckAreaEndCoords.y() >= a_Point.y()) )
	{
		return true;
	}

	return false;
}

// Process mouse events from controls.




// Process key events from controls.


// Function to reset checking area coordinates.
void
GDTEditableControl::resetCheckingAreaCoords()
{
}

// Functions to work with editing object existing state.
void
GDTEditableControl::createEditingObject()
{
	if( m_pObject )
		m_pObject->Show();
}

void
GDTEditableControl::destroyEditingObject()
{
	if( m_pObject )
		m_pObject->Hide();
}

// Function to manipulate with selection checker.
void
GDTEditableControl::select( bool a_bIsSelected )
{
	GDTEditableObject::select( a_bIsSelected );

	if( !a_bIsSelected )
		setCursor( m_DefaultCursor );
}

// Function to set cursor on control.
void
GDTEditableControl::setCursor( const wxCursor &a_Cursor )
{
	if( m_pObject )
	{
		m_pObject->SetCursor( a_Cursor );
		wxWindowList childrenList = m_pObject->GetChildren();
		wxWindowList::iterator it = childrenList.begin();
		wxWindowList::iterator endIt = childrenList.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			wxWindow *pChild = static_cast<wxWindow*>( *it );
			if( !pChild )
				continue;

			pChild->SetCursor( a_Cursor );
		}
	}
}

} // namespace GDTEditor
