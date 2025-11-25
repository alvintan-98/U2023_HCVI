#include "GDTEditableCustomControl.h"
#include "GDTEditableDCPicture.h"

#include <algorithm>
#include <sstream>

namespace GDTEditor
{

// Static member function to destroy members of pictures.
void
GDTEditableCustomControl::destroySubPicture( GDTEditableDCPicture *a_pControl )
{
	delete a_pControl;
	a_pControl = GDT_NULL;
}

// Default constructor.
GDTEditableCustomControl::GDTEditableCustomControl()
: GDTEditableControl()
, m_DrawingWidth( 0.0 )
, m_DrawingHeight( 0.0 )
{
#ifdef ALLOW_TO_RESIZE_CUSTOM_CONTROLS
	m_bChangeableWidthChecker = true;
	m_bChangeableHeightChecker = true;
#endif
	m_bConstantSizeChecker = true;
	m_bHasSubContols = true;
	m_bHasObject = false;
}

// Copy constructor.
GDTEditableCustomControl::GDTEditableCustomControl( const GDTEditableCustomControl &a_Obj )
: GDTEditableControl( a_Obj )
, m_DrawingWidth( 0.0 )
, m_DrawingHeight( 0.0 )
{
	m_DrawingWidth = a_Obj.m_DrawingWidth;
	m_DrawingHeight = a_Obj.m_DrawingHeight;
}

// Virtual destructor (the base implementation should be in the child class).
GDTEditableCustomControl::~GDTEditableCustomControl()
{
	destroyAndClearSubControls();
}

// Assignment operator.
GDTEditableCustomControl&
GDTEditableCustomControl::operator=( const GDTEditableCustomControl &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	m_DrawingWidth = a_Obj.m_DrawingWidth;
	m_DrawingHeight = a_Obj.m_DrawingHeight;

	if( m_pControlRepres && m_pControlRepres->getAdditionalDataChecker() )
		loadFromRepData();

	return *this;
}

// Set data from string.
// In error case should throw IncorrectDataStringExpt exception.
void
GDTEditableCustomControl::setDataFromString( const std::string &a_strDataString,
											 const GDT_Edit_Point &a_ShiftPoint )
{
	// Check if shift point must be used.
	bool bUseShiftPoint = (a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 )) ? true : false;

	// Check if data is empty.
	if( a_strDataString.empty() )
	{
		throw ErrorProcessor( Err_Data_For_Loading_Is_Empty );
		return;
	}

	// Get data from received string and fill members.
	std::string strData;
	int iNumeric;

	GDT_Edit_Point startPoint;

	// Get and set name.
	g_getSubString( a_strDataString, Open_Cntrl_Name, Close_Cntrl_Name, 0, strData );
	if( !(strData.empty()) )
		m_strName = strData;

	// Get and set x1.
	g_getSubString( a_strDataString, Open_Cntrl_X1, Close_Cntrl_X1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			startPoint.x() = iNumeric;

		// Set offset.
		if( bUseShiftPoint )
			startPoint.x() += a_ShiftPoint.x();
	}

	// Get and set y1.
	g_getSubString( a_strDataString, Open_Cntrl_Y1, Open_Cntrl_Y1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			startPoint.y() = iNumeric;

		// Set offset.
		if( bUseShiftPoint )
			startPoint.y() += a_ShiftPoint.y();
	}

	// Set start coordinates.
	// setStartCoords( startPoint );
	m_StartCoords = startPoint;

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
		m_strSimulateEnums = strData;

	// Get data for pictures.
	std::string strPicturesData;
	g_getSubString( a_strDataString, Open_Pictures_Group, Close_Pictures_Group, 0, strPicturesData );
	if( strPicturesData.empty() )
	{
		throw ErrorProcessor( Err_Data_For_Loading_Is_Empty );
		return;
	}

	// Destroy sub objects.
	destroyAndClearSubControls();

	// Combine pictures in container.
	DataOfEditableObjects_t picturesCont;
	DataOfEditableObjects_t elemsCont;
	combinePicturesAndElements( strPicturesData, picturesCont, elemsCont );
	elemsCont.clear();

	// Load pictures from file data.
	loadPictures( picturesCont );
	picturesCont.clear();

/*
	// Calculate custom control size.
	setCustomControlSize();
*/

	// Set width and height of custom control from file.
	GDT_Edit_Point endPoint;

	// Get and set x1.
	g_getSubString( a_strDataString, Open_Cntrl_X2, Close_Cntrl_X2, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			endPoint.x() = iNumeric;
	}

	// Get and set y2.
	g_getSubString( a_strDataString, Open_Cntrl_Y2, Open_Cntrl_Y2, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			endPoint.y() = iNumeric;
	}

	// Set width and height;
	m_Width = endPoint.x();
	m_Height = endPoint.y();

	m_EndCoords.x() = m_StartCoords.x() + m_Width;
	m_EndCoords.y() = m_StartCoords.y() + m_Height;

	m_DrawingWidth = m_Width;
	m_DrawingHeight = m_Height;
}

// Set data to string.
std::string
GDTEditableCustomControl::setDataInString( const std::string &a_strSpacing,
										   bool a_bFromCopyCut,
										   const GDT_Edit_Point &/*a_ShiftPoint*/ )
{
	std::stringstream sstrFileData;
	std::string strCurSpacing = a_strSpacing + Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open control.
	sstrFileData << strCurSpacing << Open_Control_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set custom control name in data string.
	if( !m_strName.empty() )
		sstrFileData << strCurSpacing << Open_Cntrl_Name << getName() << Close_Cntrl_Name << std::endl;

	// Set custom control type in data string.
	sstrFileData << strCurSpacing << Open_Cntrl_Type << Cntrl_Type_Custom << Close_Cntrl_Type << std::endl;

	// Set current state if function called from copy or cut command.
	if( a_bFromCopyCut )
		sstrFileData << strCurSpacing << Open_Cntrl_State << m_iCurrentState << Close_Cntrl_State << std::endl;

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

	// Open pictures group.
	sstrFileData << strCurSpacing << Open_Pictures_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set pictures data in string.
	GDTEditableSubDCPicturesContIter_t it = m_GDTSubDCPicturesCont.begin();
	GDTEditableSubDCPicturesContIter_t endIt = m_GDTSubDCPicturesCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;
		sstrFileData << (*it)->setDataInString( strCurSpacing );
	}

	// Close pictures group.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Pictures_Group << std::endl;

	// Close control.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Control_Group << std::endl;

	return sstrFileData.str();
}

// Draw GDT control.
void
GDTEditableCustomControl::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
	if( !a_bSelected )
	{
		if( m_GDTSubDCPicturesCont.empty() ||
			(m_iCurrentState < 0) ||
			(m_iCurrentState >= (int)(m_GDTSubDCPicturesCont.size())) )
		{
			return;
		}

		GDT_Edit_Point shiftPoint = m_StartCoords + a_ShiftPoint;

		// Save old pen and brush brush.
		wxPen oldPen = a_DrawingDC.GetPen();
		wxBrush oldBrush = a_DrawingDC.GetBrush();

		// Set custom pen and brush.
		a_DrawingDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
		a_DrawingDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );

		// Draw rectangle.
		wxRect drawingRect = g_getRectangleByPoints( m_StartCoords, m_EndCoords, 0.0 );
		drawingRect.SetWidth( g_roundToInt( m_DrawingWidth - 1 ) );
		drawingRect.SetHeight( g_roundToInt( m_DrawingHeight - 1 ) );
		a_DrawingDC.DrawRectangle( drawingRect );

		// Draw sub controls.
		if( m_GDTSubDCPicturesCont[m_iCurrentState] )
			m_GDTSubDCPicturesCont[m_iCurrentState]->draw( a_DrawingDC, a_bSelected, shiftPoint );

		// Restore old pen and brush.
		a_DrawingDC.SetPen( oldPen );
		a_DrawingDC.SetBrush( oldBrush );
	}

	GDTEditableObject::draw( a_DrawingDC );
}

// Returns container of sub pictures.
const GDTEditableSubDCPicturesCont_t&
GDTEditableCustomControl::getSubPicturesCont() const
{
	return m_GDTSubDCPicturesCont;
}

/*
// Calculate custom control size.
void
GDTEditableCustomControl::setCustomControlSize()
{
// 	m_Width = 0.0;
// 	m_Height = 0.0;

	m_DrawingWidth = 0.0;
	m_DrawingHeight = 0.0;

	if( !(m_GDTSubDCPicturesCont.empty()) )
	{
		// Get minimal and maximal coordinates of all controls.
		GDT_EDIT_DOUBLE minX = MAXIMAL_DOUBLE_VALUE;
		GDT_EDIT_DOUBLE minY = MAXIMAL_DOUBLE_VALUE;
		GDT_EDIT_DOUBLE maxX = 0.0;
		GDT_EDIT_DOUBLE maxY = 0.0;
		GDTEditableSubDCPicturesContConstIter_t it = m_GDTSubDCPicturesCont.begin();
		GDTEditableSubDCPicturesContConstIter_t endIt = m_GDTSubDCPicturesCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			// Get maximal and minimal coordinates.
			minX = gdt_edit_min( minX, (*it)->getStartCoords().x() );
			minY = gdt_edit_min( minY, (*it)->getStartCoords().y() );
			minX = gdt_edit_min( minX, (*it)->getEndCoords().x() );
			minY = gdt_edit_min( minY, (*it)->getEndCoords().y() );
			maxX = gdt_edit_max( maxX, (*it)->getStartCoords().x() );
			maxY = gdt_edit_max( maxY, (*it)->getStartCoords().y() );
			maxX = gdt_edit_max( maxX, (*it)->getEndCoords().x() );
			maxY = gdt_edit_max( maxY, (*it)->getEndCoords().y() );
		}

		// Set size.
/ *
		m_Width = fabs( maxX - minX );
		m_Height = fabs( maxY - minY );

		m_Width += (minX * 2);
		m_Height += (minY * 2);
* /

		m_DrawingWidth = fabs( maxX - minX );
		m_DrawingHeight = fabs( maxY - minY );

		m_DrawingWidth += (minX * 2);
		m_DrawingHeight += (minY * 2);
	}

	// Set end coordinates.
// 	m_EndCoords.x() = m_StartCoords.x() + m_Width;
// 	m_EndCoords.y() = m_StartCoords.y() + m_Height;
}
*/

// Function to destroy and clear sub controls.
void
GDTEditableCustomControl::destroyAndClearSubControls()
{
	// Delete and clear sub controls container.
	std::for_each( m_GDTSubDCPicturesCont.begin(),
				   m_GDTSubDCPicturesCont.end(),
				   destroySubPicture );
	m_GDTSubDCPicturesCont.clear();
}

// Load pictures from representation data.
void
GDTEditableCustomControl::loadFromRepData()
{
	if( !m_pControlRepres )
		return;

	// Get additional data string.
	std::string strAdditionalData = m_pControlRepres->getAdditionalData();

	// Get name.
	std::string strData;
	g_getSubString( strAdditionalData, Open_Cntrl_Name, Close_Cntrl_Name, 0, strData );
	if( !(strData.empty()) )
		setName( strData );

	// Get shift point.
	std::string strShiftPoint;
	int iNumeric;
	g_getSubString( strAdditionalData, Open_Snap_Shift_Size, Close_Snap_Shift_Size, 0, strShiftPoint );
	if( !(strShiftPoint.empty()) )
	{
		// Set width.
		g_getSubString( strAdditionalData, Open_Snap_Shift_Size_W, Close_Snap_Shift_Size_W, 0, strData );
		std::istringstream inpStreamX( strData );
		if( inpStreamX >> iNumeric )
			m_ShiftPoint.x() = iNumeric;

		// Set height.
		g_getSubString( strAdditionalData, Open_Snap_Shift_Size_H, Close_Snap_Shift_Size_H, 0, strData );
		std::istringstream inpStreamY( strData );
		if( inpStreamY >> iNumeric )
			m_ShiftPoint.y() = iNumeric;
	}

	GDT_Edit_Point startPoint;

	// Get and set x1.
	g_getSubString( strAdditionalData, Open_Cntrl_X1, Close_Cntrl_X1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			startPoint.x() = iNumeric;
	}

	// Get and set y1.
	g_getSubString( strAdditionalData, Open_Cntrl_Y1, Open_Cntrl_Y1, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			startPoint.y() = iNumeric;
	}

	// Set start coordinates.
	// setStartCoords( startPoint );
	m_StartCoords = startPoint;

	// Get data for pictures.
	std::string strPicturesData;
	g_getSubString( strAdditionalData, Open_Pictures_Group, Close_Pictures_Group, 0, strPicturesData );
	if( strPicturesData.empty() )
	{
		throw ErrorProcessor( Err_Data_For_Loading_Is_Empty );
		return;
	}

	// Destroy sub objects.
	destroyAndClearSubControls();

	// Combine elements in container.
	DataOfEditableObjects_t picturesCont;
	DataOfEditableObjects_t elemsCont;
	combinePicturesAndElements( strPicturesData, picturesCont, elemsCont );
	elemsCont.clear();

	// Load pictures from file data.
	loadPictures( picturesCont );
	picturesCont.clear();

/*
	// Calculate custom control size.
	setCustomControlSize();
*/

	// Set width and height of custom control from file.
	GDT_Edit_Point endPoint;

	// Get and set x1.
	g_getSubString( strAdditionalData, Open_Cntrl_X2, Close_Cntrl_X2, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			endPoint.x() = iNumeric;
	}

	// Get and set y2.
	g_getSubString( strAdditionalData, Open_Cntrl_Y2, Open_Cntrl_Y2, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			endPoint.y() = iNumeric;
	}

	// Set width and height;
	m_Width = endPoint.x();
	m_Height = endPoint.y();

	m_EndCoords.x() = m_StartCoords.x() + m_Width;
	m_EndCoords.y() = m_StartCoords.y() + m_Height;

	m_DrawingWidth = m_Width;
	m_DrawingHeight = m_Height;
}

// Load pictures from file data.
void
GDTEditableCustomControl::loadPictures( DataOfEditableObjects_t &a_PicturesCont )
{
	// Destroy all sub pictures.
	destroyAndClearSubControls();

	// Create sub pictures.
	createObjects( a_PicturesCont, m_pWorkingAreaWindow, m_pGDTEditingEngine, GDT_NULL, dc_picture_fam_type, false );

	// Copy all sub objects in processing pictures container.
	GDTEditableObjectsContIter_t it = m_CreatedObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_CreatedObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( (*it) && ((*it)->getFamilyType() == dc_picture_fam_type) )
			m_GDTSubDCPicturesCont.push_back( dynamic_cast<GDTEditableDCPicture*>( *it ) );
	}

	// Set custom states count.
	setCustomStatesCount( (int)(m_GDTSubDCPicturesCont.size()) );

/*
	setCustomControlSize();
*/
}

} // namespace GDTEditor
