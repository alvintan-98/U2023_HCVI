#include "GDTEditableControlLed.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlLed::GDTEditableControlLed()
: GDTEditableControl()
{
	m_bHasObject = false;
	m_bCircularShapeChecker = true;
	m_iCountOfStates = 2;
}

// Copy constructor.
GDTEditableControlLed::GDTEditableControlLed( const GDTEditableControlLed &a_Obj )
: GDTEditableControl( a_Obj )
{
}

// Destructor.
GDTEditableControlLed::~GDTEditableControlLed()
{
}

// Assignment operator.
GDTEditableControlLed&
GDTEditableControlLed::operator=( const GDTEditableControlLed &a_Obj )
{
	GDTEditableControl::operator=( a_Obj );

	return *this;
}

// Draw GDT control.
void
GDTEditableControlLed::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
	if( !a_bSelected )
	{
		if( !m_bResizingMode )
		{
			//Save old pen and brush.
			wxPen oldPen = a_DrawingDC.GetPen();
			wxBrush oldBrush = a_DrawingDC.GetBrush();

			GDT_Edit_Point drawingStartPoint = m_StartCoords;
			GDT_Edit_Point drawingEndPoint = m_EndCoords;

			// Use shift point if it is necessary.
			if( a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 ) )
			{
				drawingStartPoint += a_ShiftPoint;
				drawingEndPoint += a_ShiftPoint;
			}

			// Set custom pen and brush.
			a_DrawingDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 2 ) );
			wxColor brushColor( 255, 0, 0 );
			if( m_iCurrentState == 0 )
			{
				brushColor = wxColor( 150, 150, 150 );
			}
			a_DrawingDC.SetBrush( wxBrush( brushColor ) );

			// Draw ellipse.
			a_DrawingDC.DrawEllipse( g_getRectangleByPoints( drawingStartPoint, drawingEndPoint, 0.0 ) );

			// Restore old pen and brush.
			a_DrawingDC.SetPen( oldPen );
			a_DrawingDC.SetBrush( oldBrush );
		}
	}

	GDTEditableControl::draw( a_DrawingDC );
}

} // namespace GDTEditor
