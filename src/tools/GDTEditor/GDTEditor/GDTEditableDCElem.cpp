#include "GDTEditableDCElem.h"
#include "WorkingAreaWindow.h"

#include "wx/stattext.h"

#include <sstream>

namespace GDTEditor
{

// Default constructor.
GDTEditableDCElem::GDTEditableDCElem()
: GDTEditableObject()
{
}

// Copy constructor.
GDTEditableDCElem::GDTEditableDCElem( const GDTEditableDCElem &a_Obj )
: GDTEditableObject( a_Obj )
{
}

// Virtual destructor (the base implementation should be in the child class).
GDTEditableDCElem::~GDTEditableDCElem()
{
}

// Assignment operator.
GDTEditableDCElem&
GDTEditableDCElem::operator=( const GDTEditableDCElem &a_Obj )
{
	GDTEditableObject::operator=( a_Obj );

	return *this;
}

// For color.
void
GDTEditableDCElem::setColorIndex( Color_Index a_ColorInrex )
{
	GDTEditableObject::setColorIndex( a_ColorInrex );

	// Set corresponding color.
	switch( m_ColorInrex )
	{
	case brown_color_index:
		m_CurColor = wxColor( 125, 70, 0 );
		break;

	case yellow_color_index:
		m_CurColor = wxColor( 255, 255, 0 );
		break;

	case red_color_index:
		m_CurColor = wxColor( 255, 0, 0 );
		break;

	case green_color_index:
		m_CurColor = wxColor( 0, 255, 0 );
		break;

	case blue_color_index:
		m_CurColor = wxColor( 0, 0, 255 );
		break;

	default:
		m_CurColor = wxColor( 0, 0, 0 );
		break;
	}
}

// For text font.
void
GDTEditableDCElem::setTextFontFamily( Font_Family a_TextFontFam )
{
	GDTEditableObject::setTextFontFamily( a_TextFontFam );

	// Set current font family.
	switch( m_TextFontFam )
	{
	case decorative_font:
		m_CurFontFamily = wxFONTFAMILY_DECORATIVE;
		break;

	case roman_font:
		m_CurFontFamily = wxFONTFAMILY_ROMAN;
		break;

	case script_font:
		m_CurFontFamily = wxFONTFAMILY_SCRIPT;
		break;

	case swiss_font:
		m_CurFontFamily = wxFONTFAMILY_SWISS;
		break;

	case modern_font:
		m_CurFontFamily = wxFONTFAMILY_MODERN;
		break;

	case teletype_font:
		m_CurFontFamily = wxFONTFAMILY_TELETYPE;
		break;

	default:
		m_CurFontFamily = wxFONTFAMILY_DEFAULT;
		// m_CurFontFamily = wxFONTFAMILY_SWISS;
		break;
	}
}

// Set data from string.
// In error case should throw IncorrectDataStringExpt exception.
void
GDTEditableDCElem::setDataFromString( const std::string &a_strDataString,
									  const GDT_Edit_Point &a_ShiftPoint )
{
	// Check if shift point must be used.
	bool bUseShiftPoint = (a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 )) ? true : false;

	// Check if data is empty.
	if( a_strDataString.empty() )
		throw ErrorProcessor( Err_Data_For_Loading_Is_Empty );

	// Get data from received string and fill members.
	std::string strData;
	int iNumeric;

	// Get type.
	std::string strType;
	g_getSubString( a_strDataString, Open_Elem_Type, Close_Elem_Type, 0, strType );
	// Make type case sensitive.
	g_makeStringCaseSensitive( strType, strType );

	GDT_Edit_Point startPoint;
	GDT_Edit_Point endPoint;

	// Get and set x1.
	g_getSubString( a_strDataString, Open_Elem_X1, Close_Elem_X1, 0, strData );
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
	g_getSubString( a_strDataString, Open_Elem_Y1, Close_Elem_Y1, 0, strData );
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
	if( getCenteredShapeChecker() )
		startPoint += m_ShiftPoint;
	setStartCoords( startPoint );

	if( !m_bConstantSizeChecker )
	{
		// Get and set x2.
		g_getSubString( a_strDataString, Open_Elem_X2, Close_Elem_X2, 0, strData );
		if( !(strData.empty()) )
		{
			std::istringstream inpStream( strData );
			if( inpStream >> iNumeric )
			{
				if( strType == Elem_Type_Line )
				{
					endPoint.x() = iNumeric;

					// Set offset.
					if( bUseShiftPoint )
						endPoint.x() += a_ShiftPoint.x();
				}
				else
				{
					endPoint.x() = m_StartCoords.x() + iNumeric;
				}
			}
		}

		// Get and set y2.
		g_getSubString( a_strDataString, Open_Elem_Y2, Close_Elem_Y2, 0, strData );
		if( !(strData.empty()) )
		{
			std::istringstream inpStream( strData );
			if( inpStream >> iNumeric )
			{
				{
					if( strType == Elem_Type_Line )
					{
						endPoint.y() = iNumeric;

						// Set offset.
						if( bUseShiftPoint )
							endPoint.y() += a_ShiftPoint.y();
					}
					else
					{
						endPoint.y() = m_StartCoords.y() + iNumeric;
					}
				}
			}
		}
	}
	else
	{
		endPoint.x() = 0.0;
		endPoint.y() = 0.0;
	}

	// Set end coordinates.
	setEndCoords( endPoint );

	// Get and set line style.
	setLineStyle( solid_style );
	g_getSubString( a_strDataString, Open_Elem_Line_Style, Close_Elem_Line_Style, 0, strData );
	if( strData == Line_Style_Solide )
		m_LineStyle = solid_style;
	else if( strData == Line_Style_Dotted )
		m_LineStyle = dotted_style;
	else if( strData == Line_Style_Transparent )
		m_LineStyle = transparent_style;

	// Get and set test string.
	g_getSubString( a_strDataString, Open_Elem_Text_String, Close_Elem_Text_String, 0, strData );
	if( !(strData.empty()) )
		m_strTextString = strData;
	setTextString( m_strTextString );

	// Get and set tag.
	g_getSubString( a_strDataString, Open_Elem_Tag, Close_Elem_Tag, 0, strData );
	if( !(strData.empty()) )
		m_strTagData = strData;

	// Get and set points.
	setTextFontPoints( 12 );
	g_getSubString( a_strDataString, Open_Elem_Points, Close_Elem_Points, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			m_uiTextFontPoints = (unsigned int)iNumeric;
		setTextFontPoints( m_uiTextFontPoints );
	}

	// Get and set font.
	setTextFontFamily( default_font );
	g_getSubString( a_strDataString, Open_Elem_Font_Family, Close_Elem_Font_Family, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
		{
			if( iNumeric < fonts_count )
				m_TextFontFam = (Font_Family)iNumeric;
			setTextFontFamily( m_TextFontFam );
		}
	}

	// Get and set color.
	setColorIndex( default_color_index );
	g_getSubString( a_strDataString, Open_Elem_Color, Close_Elem_Color, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
		{
			if( iNumeric < colors_count )
				m_ColorInrex = (Color_Index)iNumeric;
			setColorIndex( m_ColorInrex );
		}
	}

	// Get and set line width.
	setLineWidth( 1 );
	g_getSubString( a_strDataString, Open_Elem_Line_Width, Close_Elem_Line_Width, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			m_uiLineWidth = (unsigned int)iNumeric;
	}

	// Get and set visibility.
	setVisible( true );
	g_getSubString( a_strDataString, Open_Elem_Visible, Close_Elem_Visible, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
		{
			// m_bIsVisible = (iNumeric == 0) ? false : true;
			// Old project bug.
			m_bIsVisible = (iNumeric == 0) ? true : false;
		}
	}

	// Get and set filling checker.
	setFillingChecker( false );
	g_getSubString( a_strDataString, Open_Elem_Fill, Close_Elem_Fill, 0, strData );
	if( !(strData.empty()) )
	{
		std::istringstream inpStream( strData );
		if( inpStream >> iNumeric )
			m_bFill = (iNumeric == 0) ? false : true;
	}
}

// Set data to string.
std::string
GDTEditableDCElem::setDataInString( const std::string &a_strSpacing,
								    bool /*a_bFromCopyCut*/,
								    const GDT_Edit_Point &a_ShiftPoint )
{
	std::stringstream sstrFileData;
	std::string strCurSpacing = a_strSpacing + Spacing_In_Data_File;
	std::string strRemovingString = Spacing_In_Data_File;

	// Open element.
	sstrFileData << strCurSpacing << Open_Element_Group << std::endl;
	strCurSpacing += Spacing_In_Data_File;

	std::string strType = getType();

	// Set type in data string.
	if( strType == Elem_Type_Text )
		strType = Elem_Type_Text_From_File_Data;
	sstrFileData << strCurSpacing << Open_Elem_Type << strType << Close_Elem_Type << std::endl;

	// Calculate with shift point if it is necessary.
	GDT_Edit_Point startCoords = m_StartCoords;
	GDT_Edit_Point endCoords = m_EndCoords;
	if( m_pWorkingAreaWindow && m_pWorkingAreaWindow->GetInCreateCustomMode() &&
		(a_ShiftPoint != GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) ) )
	{
		startCoords -= a_ShiftPoint;
		endCoords -= a_ShiftPoint;
	}

	// Set coordinates.
	sstrFileData << strCurSpacing;
	sstrFileData << Open_Elem_X1 << g_roundToInt( startCoords.x() + m_ShiftPoint.x() ) << Close_Elem_X1 << Spacing_Between_Coords_In_Data_File;
	sstrFileData << Open_Elem_Y1 << g_roundToInt( startCoords.y() + m_ShiftPoint.y() ) << Close_Elem_Y1 << Spacing_Between_Coords_In_Data_File;

	if( (strType == Elem_Type_Text_From_File_Data) ||
		(strType == Elem_Type_Dot) )
	{
		sstrFileData << Open_Elem_X2 << 0 << Close_Elem_X2 << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Elem_Y2 << 0 << Close_Elem_Y2 << std::endl;
	}
	else if( strType == Elem_Type_Line )
	{
		sstrFileData << Open_Elem_X2 << g_roundToInt( endCoords.x() ) << Close_Elem_X2 << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Elem_Y2 << g_roundToInt( endCoords.y() ) << Close_Elem_Y2 << std::endl;
	}
	else
	{
		sstrFileData << Open_Elem_X2 << g_roundToInt( fabs( endCoords.x() - startCoords.x() ) ) << Close_Elem_X2 << Spacing_Between_Coords_In_Data_File;
		sstrFileData << Open_Elem_Y2 << g_roundToInt( fabs( endCoords.y() - startCoords.y() ) ) << Close_Elem_Y2 << std::endl;
	}

	// Set points if value is not TEXT_FONT_POINTS_DEFAULT_VALUE.
	if( m_uiTextFontPoints != TEXT_FONT_POINTS_DEFAULT_VALUE )
		sstrFileData << strCurSpacing << Open_Elem_Points << m_uiTextFontPoints << Close_Elem_Points << std::endl;

	// Set color if value is not default_color_index.
	if( m_ColorInrex != default_color_index )
		sstrFileData << strCurSpacing << Open_Elem_Color << m_ColorInrex << Close_Elem_Color << std::endl;

	// Set visibility if value is false.
	if( !m_bIsVisible )
	{
		// sstrFileData << strCurSpacing << Open_Elem_Visible << 0 << Close_Elem_Visible << std::endl;
		// Old project bug.
		sstrFileData << strCurSpacing << Open_Elem_Visible << 1 << Close_Elem_Visible << std::endl;
	}

	// Set line style.
	std::string strLineStyle = "";
	switch( m_LineStyle )
	{
	case solid_style:
		strLineStyle = Line_Style_Solide;
		break;

	case dotted_style:
		strLineStyle = Line_Style_Dotted;
		break;

	case transparent_style:
		strLineStyle = Line_Style_Transparent;
		break;

	default:
		break;
	}
	if( !(strLineStyle.empty()) )
	{
		sstrFileData << strCurSpacing << Open_Elem_Line_Style << strLineStyle << Close_Elem_Line_Style << std::endl;
	}

	// Set line width if it is not 1.
	if( m_uiLineWidth != 1 )
		sstrFileData << strCurSpacing << Open_Elem_Line_Width << m_uiLineWidth << Close_Elem_Line_Width << std::endl;

	// Set filling if value is true.
	if( m_bFill )
		sstrFileData << strCurSpacing << Open_Elem_Fill << 1 << Close_Elem_Fill << std::endl;

	// Set tag data if value is exists.
	if( !(m_strTagData.empty()) )
		sstrFileData << strCurSpacing << Open_Elem_Tag << m_strTagData << Close_Elem_Tag << std::endl;

	// Set font if it is not a default value.
	if( m_TextFontFam != default_font )
		sstrFileData << strCurSpacing << Open_Elem_Font_Family << m_TextFontFam << Close_Elem_Font_Family << std::endl;

	// Set text string if it is exists.
	if( !(m_strTextString.empty()) )
		sstrFileData << strCurSpacing << Open_Elem_Text_String << m_strTextString << Close_Elem_Text_String << std::endl;

	// Close element.
	strCurSpacing = strCurSpacing.substr( 0, strCurSpacing.size() - strRemovingString.size() );
	sstrFileData << strCurSpacing << Close_Element_Group << std::endl;

	return sstrFileData.str();
}

/*
// Draw GDT control.
void
GDTEditableDCElem::draw( wxDC &/ *a_DrawingDC* /, const GDT_Edit_Point &/ *a_ShiftPoint* / ) const
{
}
*/

} // namespace GDTEditor
