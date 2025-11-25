#include "GDTTable.h"

#include "wx/renderer.h"
#include "wx/dcclient.h"

namespace GDTEditor
{

#define CELLS_COUNT					100
#define CELL_WIDTH					40
#define CELL_HEIGHT					20
#define SCROLL_BUTTON_WIDTH			18
#define SCROLL_BUTTON_HEIGHT		18
#define MEASURE_SIZE				2

GDTTable::GDTTable( wxWindow *a_pParent, wxWindowID a_ID )
: wxControl( a_pParent, a_ID )
{
	Connect( wxEVT_PAINT, wxPaintEventHandler( GDTTable::OnPaint ) );
	SetWindowStyle( wxBORDER_NONE );
}

GDTTable::~GDTTable()
{
	Disconnect( wxEVT_PAINT, wxPaintEventHandler( GDTTable::OnPaint ) );
}

// Paint event.
void
GDTTable::OnPaint( wxPaintEvent &/*a_Event*/ )
{
	wxPaintDC paintDC( this );
	wxRect clientRect = GetClientRect();

	// Save old pen and brush.
	wxPen oldPen = paintDC.GetPen();
	wxBrush oldBrush = paintDC.GetBrush();

	// Draw white rectangle.
	paintDC.SetPen( wxPen( wxColor( 255, 255, 255 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 255, 255, 255 ) ) );
	paintDC.DrawRectangle( clientRect );

	int iClientWidth = clientRect.GetWidth();
	int iClientHeight = clientRect.GetHeight();

	// Draw table area.
	int iTableWidth = iClientWidth - MEASURE_SIZE - SCROLL_BUTTON_WIDTH;
	int iTableHeight = iClientHeight - MEASURE_SIZE - SCROLL_BUTTON_HEIGHT;
	paintDC.SetPen( wxPen( wxColor( 100, 100, 100 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 200, 200, 200 ) ) );
	paintDC.DrawRectangle( wxRect( 0, 0, iTableWidth, iTableHeight ) );

	// Draw table cells.
	int iVerSteps = iTableWidth / CELL_WIDTH;
	int iHorSteps = iTableHeight / CELL_HEIGHT;
	for( int iVer = 0; iVer <= iVerSteps; ++iVer )
	{
		if( (iVer * CELL_WIDTH) < iTableWidth )
			paintDC.DrawLine( iVer * CELL_WIDTH, 0, iVer * CELL_WIDTH, iTableHeight );
	}
	for( int iHor = 0; iHor <= iHorSteps; ++iHor )
	{
		if( (iHor * CELL_HEIGHT) < iTableHeight )
			paintDC.DrawLine( 0, iHor * CELL_HEIGHT, iTableWidth, iHor * CELL_HEIGHT );
	}

	// Draw scrolls areas.
	paintDC.SetPen( wxPen( wxColor( 230, 230, 230 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 230, 230, 230 ) ) );
	paintDC.DrawRectangle( wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, MEASURE_SIZE,
								   SCROLL_BUTTON_WIDTH, iClientHeight - SCROLL_BUTTON_HEIGHT - (2 * MEASURE_SIZE) ) );
	paintDC.DrawRectangle( wxRect( 2, iClientHeight - SCROLL_BUTTON_HEIGHT,
								   iClientWidth - SCROLL_BUTTON_WIDTH - (2 * MEASURE_SIZE), SCROLL_BUTTON_HEIGHT ) );

	// Draw scroll buttons.
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, 0,
																   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH,
																   iClientHeight - (2 * SCROLL_BUTTON_HEIGHT) - MEASURE_SIZE,
																   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( 0, iClientHeight - SCROLL_BUTTON_HEIGHT,
																   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - (2 * SCROLL_BUTTON_WIDTH) - MEASURE_SIZE,
																   iClientHeight - SCROLL_BUTTON_HEIGHT,
																   SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT ) );

	// Calculate scroll bars sizes.
	int iVertScrollBarSize = (iTableHeight * (iTableHeight - (2 * SCROLL_BUTTON_HEIGHT))) / (CELL_HEIGHT * CELLS_COUNT);
	int iHorScrollBarSize = (iTableWidth * (iTableWidth - (2 * SCROLL_BUTTON_WIDTH))) / (CELL_WIDTH * CELLS_COUNT);

	// Draw scroll bars.
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( iClientWidth - SCROLL_BUTTON_WIDTH, SCROLL_BUTTON_HEIGHT + 1,
																   SCROLL_BUTTON_WIDTH, iVertScrollBarSize ) );
	wxRendererNative::Get().DrawPushButton( this, paintDC, wxRect( SCROLL_BUTTON_WIDTH + 1, iClientHeight - SCROLL_BUTTON_HEIGHT,
																   iHorScrollBarSize, SCROLL_BUTTON_HEIGHT ) );

	paintDC.SetPen( wxPen( wxColor( 0, 0, 0 ) ) );
	paintDC.SetBrush( wxBrush( wxColor( 0, 0, 0 ) ) );

	// Draw buttons arrows.
	wxPoint polygonPoints[3];

	// Up button.
	polygonPoints[0] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 6, 10 );
	polygonPoints[1] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 9, 6 );
	polygonPoints[2] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 12, 10 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Down button.
	polygonPoints[0] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 6,
								iClientHeight - (2 * SCROLL_BUTTON_HEIGHT) - MEASURE_SIZE + 7 );
	polygonPoints[1] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 9,
								iClientHeight - (2 * SCROLL_BUTTON_HEIGHT) - MEASURE_SIZE + 11 );
	polygonPoints[2] = wxPoint( iClientWidth - SCROLL_BUTTON_WIDTH + 12,
								iClientHeight - (2 * SCROLL_BUTTON_HEIGHT) - MEASURE_SIZE + 7 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Left button.
	polygonPoints[0] = wxPoint( 10, iClientHeight - SCROLL_BUTTON_HEIGHT + 6 );
	polygonPoints[1] = wxPoint( 6, iClientHeight - SCROLL_BUTTON_HEIGHT + 9 );
	polygonPoints[2] = wxPoint( 10, iClientHeight - SCROLL_BUTTON_HEIGHT + 12 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Right button.
	polygonPoints[0] = wxPoint( iClientWidth - (2 * SCROLL_BUTTON_WIDTH) - MEASURE_SIZE + 7,
								iClientHeight - SCROLL_BUTTON_HEIGHT + 6 );
	polygonPoints[1] = wxPoint( iClientWidth - (2 * SCROLL_BUTTON_WIDTH) - MEASURE_SIZE + 11,
								iClientHeight - SCROLL_BUTTON_HEIGHT + 9 );
	polygonPoints[2] = wxPoint( iClientWidth - (2 * SCROLL_BUTTON_WIDTH) - MEASURE_SIZE + 7,
								iClientHeight - SCROLL_BUTTON_HEIGHT + 12 );
	paintDC.DrawPolygon( 3, polygonPoints );

	// Restore old pen and brush.
	paintDC.SetPen( oldPen );
	paintDC.SetBrush( oldBrush );
}

} // namespace GDTEditor
