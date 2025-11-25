#include "GDTEditableDCPicture.h"
#include "GDTEditableDCElem.h"

#include <algorithm>
#include <sstream>

namespace GDTEditor
{

#define TEXT_TOP_MARGIN					2

// Static member function to destroy members of containers.
void
GDTEditableDCPicture::destroySubControl( GDTEditableDCElem *a_pControl )
{
	delete a_pControl;
	a_pControl = GDT_NULL;
}

bool
GDTEditableDCPicture::FindSubElemByType::operator()( GDTEditableDCElem *a_pSubElem )
{
	return (a_pSubElem->getType() == m_strType);
}

// Default constructor.
GDTEditableDCPicture::GDTEditableDCPicture()
: GDTEditableObject()
{
	m_bConstantSizeChecker = true;
	m_bHasSubContols = true;
}

// Copy constructor.
GDTEditableDCPicture::GDTEditableDCPicture( const GDTEditableDCPicture &a_Obj )
: GDTEditableObject( a_Obj )
{
}

// Virtual destructor (the base implementation should be in the child class).
GDTEditableDCPicture::~GDTEditableDCPicture()
{
	destroyAndClearSubControls();
}

// Assignment operator.
GDTEditableDCPicture&
GDTEditableDCPicture::operator=( const GDTEditableDCPicture &a_Obj )
{
	GDTEditableObject::operator=( a_Obj );

	if( m_pControlRepres && m_pControlRepres->getAdditionalDataChecker() )
		loadFromRepData();

	return *this;
}

// Set data from string.
// In error case should throw IncorrectDataStringExpt exception.
void
GDTEditableDCPicture::setDataFromString( const std::string &a_strDataString,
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

	// Get and set name.
	g_getSubString( a_strDataString, Open_Pic_Name, Close_Pic_Name, 0, strData );
	if( !(strData.empty()) )
		setName( strData );

	GDT_Edit_Point startPoint;

	// Get and set x offset.
	g_getSubString( a_strDataString, Open_Pic_OffX, Close_Pic_OffX, 0, strData );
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
	g_getSubString( a_strDataString, Open_Pic_OffY, Close_Pic_OffY, 0, strData );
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
	//setStartCoords( startPoint );
	m_StartCoords = startPoint;

	// Destroy all sub objects.
	destroyAndClearSubControls();

	// Elements loading.
	// Get elements data.
	std::string strElemsData;
	g_getSubString( a_strDataString, Open_Elements_Group, Close_Elements_Group, 0, strElemsData );

	// Combine elements in container.
	DataOfEditableObjects_t elemsCont;
	combineElements( strElemsData, elemsCont );

	// Load elements from file data.
	loadElements( elemsCont );
	elemsCont.clear();

	// Calculate picture size.
	setPictureSize();
}

// Set data to string.
std::string
GDTEditableDCPicture::setDataInString( const std::string &a_strSpacing,
									   bool /*a_bFromCopyCut*/,
									   const GDT_Edit_Point &/*a_ShiftPoint*/ )
{
	std::stringstream sstrFileData;
	std::string strCurSpacing = a_strSpacing + Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open picture.
	sstrFileData << strCurSpacing << Open_Picture_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Set picture name in data string (type).
	sstrFileData << strCurSpacing << Open_Pic_Name << getName() << Close_Pic_Name << std::endl;

	// Set coordinates.
	sstrFileData << strCurSpacing;
	sstrFileData << Open_Pic_OffX << g_roundToInt( m_StartCoords.x() ) << Close_Pic_OffX << std::endl;
	sstrFileData << strCurSpacing;
	sstrFileData << Open_Pic_OffY << g_roundToInt( m_StartCoords.y() ) << Close_Pic_OffY << std::endl;

	// Open elements group.
	sstrFileData << strCurSpacing << Open_Elements_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	// Look through all elements and set there data in string.
	GDTEditableSubDCElemsContIter_t it = m_GDTSubControlsCont.begin();
	GDTEditableSubDCElemsContIter_t endIt = m_GDTSubControlsCont.end();
	for( ; it != endIt; ++it )
	{
		if( !(*it) )
			continue;

		// Set element in string.
		sstrFileData << (*it)->setDataInString( strCurSpacing );
	}

	// Close elements group.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Elements_Group << std::endl;

	// Close picture.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Picture_Group << std::endl;

	return sstrFileData.str();
}

// Draw GDT control.
void
GDTEditableDCPicture::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
	if( !a_bSelected )
	{
		// Look through all sub elements and draw them with shift point.
		GDT_Edit_Point pictureShiftPoint = m_StartCoords + a_ShiftPoint;

		GDTEditableSubDCElemsContConstIter_t it = m_GDTSubControlsCont.begin();
		GDTEditableSubDCElemsContConstIter_t endIt = m_GDTSubControlsCont.end();
		for( ; it != endIt; ++it )
		{
			if( !(*it) )
				continue;

			// Draw element.
			(*it)->draw( a_DrawingDC, a_bSelected, pictureShiftPoint );
		}

/*
		// Draw point on start coordinate.
		if( !m_bIsSubObject )
		{
		//Save old pen.
		wxPen oldPen = a_DrawingDC.GetPen();

		a_DrawingDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
		a_DrawingDC.DrawPoint( pictureShiftPoint );

		// Restore old pen.
		a_DrawingDC.SetPen( oldPen );
		}
*/
	}

	GDTEditableObject::draw( a_DrawingDC );
}

// Returns container of sub elements.
const GDTEditableSubDCElemsCont_t&
GDTEditableDCPicture::getSubElementsCont() const
{
	return m_GDTSubControlsCont;
}

// Function to destroy and clear sub controls.
void
GDTEditableDCPicture::destroyAndClearSubControls()
{
	// Delete and clear sub controls container.
	std::for_each( m_GDTSubControlsCont.begin(),
				   m_GDTSubControlsCont.end(),
				   destroySubControl );
	m_GDTSubControlsCont.clear();
}

// Load elements from representation data.
void
GDTEditableDCPicture::loadFromRepData()
{
	if( !m_pControlRepres )
		return;

	// Get additional data string.
	std::string strAdditionalData = m_pControlRepres->getAdditionalData();

	// Get name.
	std::string strData;
	g_getSubString( strAdditionalData, Open_Pic_Name, Close_Pic_Name, 0, strData );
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

	// Destroy all sub objects.
	destroyAndClearSubControls();

	// Elements loading.
	// Get elements data.
	std::string strElemsData;
	g_getSubString( strAdditionalData, Open_Elements_Group, Close_Elements_Group, 0, strElemsData );

	// Combine elements in container.
	DataOfEditableObjects_t elemsCont;
	combineElements( strElemsData, elemsCont );

	// Load elements from file data.
	loadElements( elemsCont );

	// Calculate picture size.
	setPictureSize();
}

// Calculate picture size.
void
GDTEditableDCPicture::setPictureSize()
{
	m_Width = 0.0;
	m_Height = 0.0;

	if( !(m_GDTSubControlsCont.empty()) )
	{
		// Get minimal and maximal coordinates of all controls.
		GDT_EDIT_DOUBLE minX = MAXIMAL_DOUBLE_VALUE;
		GDT_EDIT_DOUBLE minY = MAXIMAL_DOUBLE_VALUE;
		GDT_EDIT_DOUBLE maxX = 0.0;
		GDT_EDIT_DOUBLE maxY = 0.0;
		GDTEditableSubDCElemsContConstIter_t it = m_GDTSubControlsCont.begin();
		GDTEditableSubDCElemsContConstIter_t endIt = m_GDTSubControlsCont.end();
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
		m_Width = fabs( maxX - minX );
		m_Height = fabs( maxY - minY );

		m_Width += (minX * 2);
		m_Height += (minY * 2);
	}

	// Set end coordinates.
	m_EndCoords.x() = m_StartCoords.x() + m_Width;
	m_EndCoords.y() = m_StartCoords.y() + m_Height;
}

// Load elements from file data.
void
GDTEditableDCPicture::loadElements( DataOfEditableObjects_t &a_ElemsCont )
{
	// Destroy all sub elements.
	destroyAndClearSubControls();

	// Create sub elements.
	createObjects( a_ElemsCont, m_pWorkingAreaWindow, m_pGDTEditingEngine, GDT_NULL, dc_elem_fam_type, false );

	// Copy all sub objects in processing elements container.
	GDTEditableObjectsContIter_t it = m_CreatedObjectsCont.begin();
	GDTEditableObjectsContIter_t endIt = m_CreatedObjectsCont.end();
	for( ; it != endIt; ++it )
	{
		if( (*it) && ((*it)->getFamilyType() == dc_elem_fam_type) )
			m_GDTSubControlsCont.push_back( dynamic_cast<GDTEditableDCElem*>( *it ) );
	}

	setPictureSize();
}

} // namespace GDTEditor
