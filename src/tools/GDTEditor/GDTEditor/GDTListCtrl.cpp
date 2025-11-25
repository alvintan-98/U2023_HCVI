#include "GDTListCtrl.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

#define TEXT_MEASURE				2
#define CELLS_COUNT					100
#define CELL_WIDTH					40
#define CELL_HEIGHT					20
#define SCROLL_BUTTON_WIDTH			15
#define SCROLL_BUTTON_HEIGHT		15
#define MEASURE_SIZE				4

GDTListCtrl::GDTListCtrl( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID )
, m_DrawScrollBars( no_scroll )
, m_iSimStringsWidth( TEXT_MEASURE )
, m_iSimStringsHeight( TEXT_MEASURE )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTListCtrl::OnPaint ) );
	Connect( wxEVT_SIZE, wxSizeEventHandler( GDTListCtrl::OnSize ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTListCtrl::~GDTListCtrl()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTListCtrl::OnPaint ) );
	Disconnect( wxEVT_SIZE, wxSizeEventHandler( GDTListCtrl::OnSize ) );
}

// Sets simulation enums.
void
GDTListCtrl::SetSimulationEnums( const std::string &a_strSimulateEnums )
{
	m_SimulationEnumsCont.clear();

	// Separate simulation enums into strings and add them to container.
	SubStringsCont_t simulationStringsCont;
	g_separateStringToSubStrings( a_strSimulateEnums, simulationStringsCont, ',' );
	SubStringsContIter_t stdIt = simulationStringsCont.begin();
	SubStringsContIter_t stdEndIt = simulationStringsCont.end();
	for( ; stdIt != stdEndIt; ++stdIt )
	{
		m_SimulationEnumsCont.push_back( g_stdStr2wxStr( *stdIt ) );
	}

	// Check which scroll bar should be drawn based on simulate enums string.
	CheckScrollsDrawing();

	Refresh();
}

// Paint event.
void
GDTListCtrl::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();

	// Save old pen and brush.
	wxPen oldPen = paintDC.GetPen();
	wxBrush oldBrush = paintDC.GetBrush();

/*
	// Draw white rectangle.
	paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect );
*/

	int iClientWidth = clientRect.GetWidth();
	int iClientHeight = clientRect.GetHeight();

	// Draw list control area.
	int iListControlWidth = iClientWidth;
	int iListControlHeight = iClientHeight;
	if( (m_DrawScrollBars == vertical_scroll) || (m_DrawScrollBars == both_scrolls) )
		iListControlWidth -= (MEASURE_SIZE + SCROLL_BUTTON_WIDTH);
	if( (m_DrawScrollBars == horizontal_scroll) || (m_DrawScrollBars == both_scrolls) )
		iListControlHeight -= (MEASURE_SIZE + SCROLL_BUTTON_HEIGHT);

	paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( wxRect( 0, 0, iListControlWidth, iListControlHeight ) );

	// Draw simulation strings.
	wxFont font = paintDC.GetFont();
	font.SetPointSize( 9 );
	paintDC.SetFont( font );
	int iXCoord = TEXT_MEASURE;
	int iYCoord = TEXT_MEASURE;
	SimulationEnumsContIter_t it = m_SimulationEnumsCont.begin();
	SimulationEnumsContIter_t endIt = m_SimulationEnumsCont.end();
	for( ; it != endIt; ++it )
	{
		paintDC.DrawText( *it, iXCoord, iYCoord );
		int iTextWidth = 0;
		int iTextHeight = 0;
		paintDC.GetTextExtent( *it, &iTextWidth, &iTextHeight );
		iYCoord += (iTextHeight + TEXT_MEASURE);
	}

	if( m_DrawScrollBars != no_scroll )
	{
		if( (m_DrawScrollBars == vertical_scroll) || (m_DrawScrollBars == both_scrolls) )
		{
			// Draw white rectangles under scroll bars.
			paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
			paintDC.DrawRectangle( iListControlWidth, 0, iClientWidth - iListControlWidth, iClientHeight );

			// Draw scrolls areas.
			paintDC.SetPen( wxPen( wxColor( 230, 230, 230 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 230, 230, 230 ) ) );

			int iHeightMeasure = SCROLL_BUTTON_HEIGHT;
			int iScrollAreaHeightMeasure = 0;
			if( m_DrawScrollBars == both_scrolls )
			{
				iHeightMeasure += (SCROLL_BUTTON_HEIGHT + MEASURE_SIZE);
				iScrollAreaHeightMeasure = (SCROLL_BUTTON_HEIGHT + MEASURE_SIZE);
			}

			paintDC.DrawRectangle( wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, MEASURE_SIZE,
										   SCROLL_BUTTON_WIDTH, iClientHeight - iScrollAreaHeightMeasure - MEASURE_SIZE ) );

			// Draw scroll buttons.
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, 0,
																		   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH,
																		   iClientHeight - iHeightMeasure,
																		   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );

			// Calculate scroll bars sizes.
			int iScrollAreaHeight = iClientHeight - (2 * SCROLL_BUTTON_HEIGHT);
			if( m_DrawScrollBars == both_scrolls )
				iScrollAreaHeight -= (MEASURE_SIZE + SCROLL_BUTTON_HEIGHT);
			int iVertScrollBarSize = (iListControlHeight * iScrollAreaHeight) / m_iSimStringsHeight;
			if( iVertScrollBarSize > iScrollAreaHeight )
				iVertScrollBarSize = iScrollAreaHeight;

			// Draw scroll bars.
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT + 1,
																		   SCROLL_BUTTON_WIDTH, iVertScrollBarSize ) );

			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 0, 0, 0 ) ) );

			// Draw buttons arrows.
			wxPoint polygonPoints[3];

			// Up button.
			polygonPoints[0] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 4, 8 );
			polygonPoints[1] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 7, 4 );
			polygonPoints[2] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 10, 8 );
			paintDC.DrawPolygon( 3, polygonPoints );

			// Down button.
			polygonPoints[0] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 4,
										iClientHeight - iHeightMeasure + 5 );
			polygonPoints[1] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 7,
										iClientHeight - iHeightMeasure + 9 );
			polygonPoints[2] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 10,
										iClientHeight - iHeightMeasure + 5 );
			paintDC.DrawPolygon( 3, polygonPoints );
		}

		if( (m_DrawScrollBars == horizontal_scroll) || (m_DrawScrollBars == both_scrolls) )
		{
			// Draw white rectangles under scroll bars.
			paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
			paintDC.DrawRectangle( 0, iListControlHeight, iClientWidth, iClientHeight - iListControlHeight );

			// Draw scrolls areas.
			paintDC.SetPen( wxPen( wxColor( 230, 230, 230 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 230, 230, 230 ) ) );

			int iWidthMeasure = SCROLL_BUTTON_HEIGHT;
			int iScrollAreaWidthMeasure = 0;
			if( m_DrawScrollBars == both_scrolls )
			{
				iWidthMeasure += (SCROLL_BUTTON_HEIGHT + MEASURE_SIZE);
				iScrollAreaWidthMeasure = (SCROLL_BUTTON_HEIGHT + MEASURE_SIZE);
			}

			paintDC.DrawRectangle( wxRect( 2, iClientHeight - SCROLL_BUTTON_HEIGHT,
										   iClientWidth - iScrollAreaWidthMeasure - MEASURE_SIZE, SCROLL_BUTTON_HEIGHT ) );

			// Draw scroll buttons.
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( 0, iClientHeight - SCROLL_BUTTON_HEIGHT,
																		   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - iWidthMeasure,
																		   iClientHeight - SCROLL_BUTTON_HEIGHT,
																		   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );

			// Calculate scroll bars sizes.
			int iScrollAreaWidth = iClientWidth - (2 * SCROLL_BUTTON_WIDTH);
			if( m_DrawScrollBars == both_scrolls )
				iScrollAreaWidth -= (MEASURE_SIZE + SCROLL_BUTTON_WIDTH);
			int iHorScrollBarSize = (iListControlWidth * iScrollAreaWidth) / m_iSimStringsWidth;
			if( iHorScrollBarSize > iScrollAreaWidth )
				iHorScrollBarSize = iScrollAreaWidth;

			// Draw scroll bars.
			wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( SCROLL_BUTTON_WIDTH + 1, iClientHeight - SCROLL_BUTTON_HEIGHT,
																		   iHorScrollBarSize, SCROLL_BUTTON_HEIGHT ) );

			paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
			paintDC.SetBrush( wxBrush( wxColor( 0, 0, 0 ) ) );

			// Draw buttons arrows.
			wxPoint polygonPoints[3];

			// Left button.
			polygonPoints[0] = wxPoint( 8, iClientHeight - SCROLL_BUTTON_HEIGHT + 4 );
			polygonPoints[1] = wxPoint( 4, iClientHeight - SCROLL_BUTTON_HEIGHT + 7 );
			polygonPoints[2] = wxPoint( 8, iClientHeight - SCROLL_BUTTON_HEIGHT + 10 );
			paintDC.DrawPolygon( 3, polygonPoints );

			// Right button.
			polygonPoints[0] = wxPoint( iClientWidth - iWidthMeasure + 5,
										iClientHeight - SCROLL_BUTTON_HEIGHT + 4 );
			polygonPoints[1] = wxPoint( iClientWidth - iWidthMeasure + 9,
										iClientHeight - SCROLL_BUTTON_HEIGHT + 7 );
			polygonPoints[2] = wxPoint( iClientWidth - iWidthMeasure + 5,
										iClientHeight - SCROLL_BUTTON_HEIGHT + 10 );
			paintDC.DrawPolygon( 3, polygonPoints );
		}
	}

	// Restore old pen and brush.
	paintDC.SetPen( oldPen );
	paintDC.SetBrush( oldBrush );
}

// Resize event.
void
GDTListCtrl::OnSize( wxSizeEvent &a_Event )
{
	a_Event.Skip();

	// Check which scroll bar should be drawn based on simulate enums string.
	CheckScrollsDrawing();

	Refresh();
}

// Check which scroll bar should be drawn based on simulate enums string.
void
GDTListCtrl::CheckScrollsDrawing()
{
	wxRect clientRect = GetClientRect();
	m_iSimStringsWidth = TEXT_MEASURE;
	m_iSimStringsHeight = TEXT_MEASURE;

	// Set correct font.
	wxClientDC clientDC( this );
	wxFont font = clientDC.GetFont();
	font.SetPointSize( 9 );
	clientDC.SetFont( font );

	int iMaxWidth = 0;

	// Look through simulation strings and calculate size of them.
	SimulationEnumsContIter_t it = m_SimulationEnumsCont.begin();
	SimulationEnumsContIter_t endIt = m_SimulationEnumsCont.end();
	for( ; it != endIt; ++it )
	{
		int iTextWidth = 0;
		int iTextHeight = 0;
		clientDC.GetTextExtent( *it, &iTextWidth, &iTextHeight );
		iMaxWidth = gdt_edit_max( iMaxWidth, iTextWidth );
		m_iSimStringsHeight += (iTextHeight + TEXT_MEASURE);
	}
	m_iSimStringsWidth += (iMaxWidth + TEXT_MEASURE);

	// Set scroll bars drawing checker.
	int iListCtrlWidth = clientRect.GetWidth();
	int iListCtrlHeight = clientRect.GetHeight();
	if( m_iSimStringsWidth > iListCtrlWidth )
		iListCtrlHeight -= (SCROLL_BUTTON_WIDTH + MEASURE_SIZE);
	if( m_iSimStringsHeight > iListCtrlHeight )
		iListCtrlWidth -= (SCROLL_BUTTON_WIDTH + MEASURE_SIZE);

	if( (m_iSimStringsWidth <= iListCtrlWidth) && (m_iSimStringsHeight <= iListCtrlHeight) )
		m_DrawScrollBars = no_scroll;
	else if( (m_iSimStringsWidth > iListCtrlWidth) && (m_iSimStringsHeight > iListCtrlHeight) )
		m_DrawScrollBars = both_scrolls;
	else if( (m_iSimStringsWidth > iListCtrlWidth) && (m_iSimStringsHeight <= iListCtrlHeight) )
		m_DrawScrollBars = horizontal_scroll;
	else if( (m_iSimStringsWidth <= iListCtrlWidth) && (m_iSimStringsHeight > iListCtrlHeight) )
		m_DrawScrollBars = vertical_scroll;
}

} // namespace GDTEditor
