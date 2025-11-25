#include "GDTEditableElemDot.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableElemDot::GDTEditableElemDot()
: GDTEditableDCElem()
{
	m_bConstantSizeChecker = true;
	m_bDotShapeChecker = true;
	m_bCenteredShapeChecker = true;
	m_bAllowShiftPointOnCreateChecker = false;

	m_ShiftPoint = GDT_Edit_Point( 3, 3 );
	m_Width = 7;
	m_Height = 7;
}

// Copy constructor.
GDTEditableElemDot::GDTEditableElemDot( const GDTEditableElemDot &a_Obj )
: GDTEditableDCElem( a_Obj )
{
}

// Destructor.
GDTEditableElemDot::~GDTEditableElemDot()
{
}

// Assignment operator.
GDTEditableElemDot&
GDTEditableElemDot::operator=( const GDTEditableElemDot &a_Obj )
{
	GDTEditableDCElem::operator=( a_Obj );

	return *this;
}

// Draw GDT control.
void
GDTEditableElemDot::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
#ifdef NOT_DRAW_UNVISIBLES
	if( m_bIsVisible )
#endif
	{
		if( !a_bSelected )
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
			a_DrawingDC.SetPen( wxPen( m_CurColor ) );
			a_DrawingDC.SetBrush( wxBrush( m_CurColor ) );
#ifndef NOT_DRAW_UNVISIBLES
			if( !m_bIsVisible )
			{
				a_DrawingDC.SetPen( wxPen( wxColor( invisible_red, invisible_green, invisible_blue ) ) );
				a_DrawingDC.SetBrush( wxBrush( wxColor( invisible_red, invisible_green, invisible_blue ) ) );
			}
#endif

			// Draw circle.
			a_DrawingDC.DrawEllipse( g_getRectangleByPoints( drawingStartPoint, drawingEndPoint, 0.0 ) );

			// Restore old pen and brush.
			a_DrawingDC.SetPen( oldPen );
			a_DrawingDC.SetBrush( oldBrush );
		}
	}

	GDTEditableDCElem::draw( a_DrawingDC );
}

} // namespace GDTEditor
