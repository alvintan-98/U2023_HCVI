#include "GDTEditableElemText.h"
#include "WorkingAreaWindow.h"

// #include "wx/stattext.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

#define FONT_POINTS_APPROXIMATION		3

// Default constructor.
GDTEditableElemText::GDTEditableElemText()
: GDTEditableDCElem()
, m_CurFontFamily( wxFONTFAMILY_DEFAULT )
, m_strFontFaceName( GDT_EMPTY_WX_STRING )
{
	m_strTextString = "Graphic Text";
	m_bConstantSizeChecker = true;
	m_bCenteredShapeChecker = true;
	m_bAllowShiftPointOnCreateChecker = false;

	calculateTextSize();
}

// Copy constructor.
GDTEditableElemText::GDTEditableElemText( const GDTEditableElemText &a_Obj )
: GDTEditableDCElem( a_Obj )
, m_CurFontFamily( wxFONTFAMILY_DEFAULT )
{
	m_CurFontFamily = a_Obj.m_CurFontFamily;

	calculateTextSize();
}

// Destructor.
GDTEditableElemText::~GDTEditableElemText()
{
}

// Assignment operator.
GDTEditableElemText&
GDTEditableElemText::operator=( const GDTEditableElemText &a_Obj )
{
	GDTEditableDCElem::operator=( a_Obj );
	m_CurFontFamily = a_Obj.m_CurFontFamily;

	calculateTextSize();

	return *this;
}

// For coordinates.
void
GDTEditableElemText::setStartCoords( const GDT_Edit_Point &a_StartCoords )
{
	GDTEditableDCElem::setStartCoords( a_StartCoords );

	calculateTextSize();
}

void
GDTEditableElemText::setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY )
{
	GDTEditableDCElem::setStartCoords( a_StartCoordX, a_StartCoordY );

	calculateTextSize();
}

void
GDTEditableElemText::setX1( GDT_EDIT_DOUBLE a_X1 )
{
	GDTEditableDCElem::setX1( a_X1 );

	calculateTextSize();
}

void
GDTEditableElemText::setY1( GDT_EDIT_DOUBLE a_Y1 )
{
	GDTEditableDCElem::setY1( a_Y1 );

	calculateTextSize();
}

// Virtual function to sets text string.
void
GDTEditableElemText::setTextString( const std::string &a_strTextString )
{
	GDTEditableDCElem::setTextString( a_strTextString );

	m_StartCoords = getStartCoords();

	// Recalculate text size.
	calculateTextSize();

	m_StartCoords += m_ShiftPoint;
	GDTEditableDCElem::setStartCoords( m_StartCoords );
}

// Virtual function to sets font family.
void
GDTEditableElemText::setTextFontFamily( Font_Family a_TextFontFam )
{
	GDTEditableDCElem::setTextFontFamily( a_TextFontFam );

	m_StartCoords = getStartCoords();

	// Set current font family.
	m_CurFontFamily = wxFONTFAMILY_DEFAULT;
	m_strFontFaceName = _("helvetica");
	switch( m_TextFontFam )
	{
	case decorative_font:
		m_CurFontFamily = wxFONTFAMILY_DECORATIVE;
		m_strFontFaceName = _("gothic");
		break;

	case roman_font:
		m_CurFontFamily = wxFONTFAMILY_ROMAN;
		m_strFontFaceName = _("new century schoolbook");
		break;

	case script_font:
		m_CurFontFamily = wxFONTFAMILY_SCRIPT;
		m_strFontFaceName = _("lucida");
		break;

	case swiss_font:
		m_CurFontFamily = wxFONTFAMILY_SWISS;
		m_strFontFaceName = _("helvetica");
		break;

	case modern_font:
		m_CurFontFamily = wxFONTFAMILY_MODERN;
		m_strFontFaceName = _("courier");
		break;

	case teletype_font:
		m_CurFontFamily = wxFONTFAMILY_TELETYPE;
		m_strFontFaceName = _("times");
		break;

	default:
		break;
	}

	// Recalculate text size.
	calculateTextSize();

	m_StartCoords += m_ShiftPoint;
	GDTEditableDCElem::setStartCoords( m_StartCoords );
}

// Virtual function to set font points.
void
GDTEditableElemText::setTextFontPoints( unsigned int a_uiTextFontPoints )
{
	GDTEditableDCElem::setTextFontPoints( a_uiTextFontPoints );

	m_StartCoords = getStartCoords();

	// Recalculate text size.
	calculateTextSize();

	m_StartCoords += m_ShiftPoint;
	GDTEditableDCElem::setStartCoords( m_StartCoords );
}

// Draw GDT control.
void
GDTEditableElemText::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
#ifdef NOT_DRAW_UNVISIBLES
	if( m_bIsVisible )
#endif
	{
		if( !a_bSelected )
		{
			//Save old text foreground and font.
			wxColor oldForeground = a_DrawingDC.GetTextForeground();
			wxFont oldFont = a_DrawingDC.GetFont();

			GDT_Edit_Point drawingPoint = m_StartCoords;

			// Use shift point if it is necessary.
			if( a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 ) )
				drawingPoint += a_ShiftPoint;

			// Set custom foreground and font.
			a_DrawingDC.SetTextForeground( m_CurColor );
#ifndef NOT_DRAW_UNVISIBLES
			if( !m_bIsVisible )
				a_DrawingDC.SetTextForeground( wxColor( invisible_red, invisible_green, invisible_blue ) );
#endif

			wxFont custFont = a_DrawingDC.GetFont();
#if 1
			custFont.SetFamily( m_CurFontFamily );
//*
			if( m_uiTextFontPoints > FONT_POINTS_APPROXIMATION )
				custFont.SetPointSize( (int)m_uiTextFontPoints - FONT_POINTS_APPROXIMATION );
			else
				custFont.SetPointSize( (int)m_uiTextFontPoints );
/*/
			custFont.SetPointSize( 8 );
//*/
			custFont.SetWeight( wxFONTWEIGHT_BOLD );
#else
// 			wxString strFont = _("-*-helvetica-*-r-*-*-12-*-*-*-*-*-*-*");
// 			custFont.SetFaceName( strFont );

			custFont.SetPointSize( (int)m_uiTextFontPoints );
			custFont.SetFaceName( m_strFontFaceName );
#endif
			a_DrawingDC.SetFont( custFont );

			// Draw text.
			drawingPoint.y() += ELEM_TEXT_DRAWING_APPROXIMATION;
			a_DrawingDC.DrawText( g_stdStr2wxStr( m_strTextString ), drawingPoint );

			// Restore old text foreground and font.
			a_DrawingDC.SetTextForeground( oldForeground );
			a_DrawingDC.SetFont( oldFont );
		}
	}

	GDTEditableDCElem::draw( a_DrawingDC );
}

// Update view after initializing.
void
GDTEditableElemText::updateWorkingArea()
{
	// Calculate text size.
	calculateTextSize();

	GDTEditableObject::updateWorkingArea();
}

// Check if given point over object area.
bool
GDTEditableElemText::isPointOnObject( const GDT_Edit_Point &a_Point,
									  bool a_bCalculateMargins,
									  bool a_bForSelection ) const
{
	GDT_Edit_Point startPoint = m_StartCoords;
	GDT_Edit_Point endPoint = m_EndCoords;
	endPoint.y() += ELEM_TEXT_DRAWING_APPROXIMATION;

	if( a_bCalculateMargins )
		getSelectedRect( startPoint, endPoint );

	return isRectangleContainsPoint( a_Point, startPoint, endPoint );
}

// Get selected rect.
void
GDTEditableElemText::getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const
{
	a_StartPoint = m_StartCoords - SELECTION_MARGIN;
	a_EndPoint = m_EndCoords + SELECTION_MARGIN;
	a_EndPoint.y() += ELEM_TEXT_DRAWING_APPROXIMATION;
}

// Calculate text size.
void
GDTEditableElemText::calculateTextSize()
{
	// TODO: Change this code.
#if 0
	try
	{
		if( m_pWorkingAreaWindow )
		{
			// Get DC and set font and points.

			// Create static test control.
			wxStaticText *pStatText = new wxStaticText( m_pWorkingAreaWindow, wxID_ANY, g_stdStr2wxStr( m_strTextString ), m_StartCoords );
			pStatText->Hide();

			// Set end coordinates.
			wxSize controlSize = pStatText->GetSize();
			m_EndCoords.x() = m_StartCoords.x() + controlSize.GetWidth();
			m_EndCoords.y() = m_StartCoords.y() + controlSize.GetHeight();

			// Set size.
			m_Width = (GDT_EDIT_DOUBLE)controlSize.GetWidth();
			m_Height= (GDT_EDIT_DOUBLE)controlSize.GetHeight();

			delete pStatText;
		}
	}
	catch( std::bad_alloc er )
	{
	}
#else
	if( m_pWorkingAreaWindow )
	{
		// Create DC.
		wxClientDC clientDC( m_pWorkingAreaWindow );

		//Save old text font.
		wxFont oldFont = clientDC.GetFont();

		// Set custom font.
		wxFont custFont = clientDC.GetFont();
#if 1
		custFont.SetFamily( m_CurFontFamily );
//*
		if( m_uiTextFontPoints > FONT_POINTS_APPROXIMATION )
			custFont.SetPointSize( (int)m_uiTextFontPoints - FONT_POINTS_APPROXIMATION );
		else
			custFont.SetPointSize( (int)m_uiTextFontPoints );
/*/
		custFont.SetPointSize( 8 );
//*/
		custFont.SetWeight( wxFONTWEIGHT_BOLD );
#else
		custFont.SetPointSize( (int)m_uiTextFontPoints );
		custFont.SetFaceName( m_strFontFaceName );
#endif
		clientDC.SetFont( custFont );

		// Get drawing text size.
		int iTextWidth = 0;
		int iTextHeight = 0;
		clientDC.GetTextExtent( g_stdStr2wxStr( m_strTextString ), &iTextWidth, &iTextHeight );

/*
		// Change end coordinates based on text size.
		m_EndCoords.x() = m_StartCoords.x() + iTextWidth;
		m_EndCoords.y() = m_StartCoords.y() + iTextHeight;
*/

		// Set size.
		m_Width = (GDT_EDIT_DOUBLE)iTextWidth;
		m_Height = (GDT_EDIT_DOUBLE)iTextHeight;

		m_ShiftPoint = GDT_Edit_Point( 0.0, m_Height );

		// Restore old text font.
		clientDC.SetFont( oldFont );
	}
#endif
}

} // namespace GDTEditor
