#include "GDTEditableElemCircle.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableElemCircle::GDTEditableElemCircle()
: GDTEditableDCElem()
{
	m_bRectangularShapeChecker = true;
	m_bCircularShapeChecker = true;
}

// Copy constructor.
GDTEditableElemCircle::GDTEditableElemCircle( const GDTEditableElemCircle &a_Obj )
: GDTEditableDCElem( a_Obj )
{
}

// Destructor.
GDTEditableElemCircle::~GDTEditableElemCircle()
{
}

// Assignment operator.
GDTEditableElemCircle&
GDTEditableElemCircle::operator=( const GDTEditableElemCircle &a_Obj )
{
	GDTEditableDCElem::operator=( a_Obj );

	return *this;
}

// Draw GDT control.
void
GDTEditableElemCircle::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
#ifdef NOT_DRAW_UNVISIBLES
	if( m_bIsVisible )
#endif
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
				Line_Style lineStyle = m_LineStyle;
				if( m_LineStyle == no_style )
					lineStyle = solid_style;
				a_DrawingDC.SetPen( wxPen( m_CurColor, (int)m_uiLineWidth, lineStyle ) );
#ifndef NOT_DRAW_UNVISIBLES
				if( !m_bIsVisible )
					a_DrawingDC.SetPen( wxPen( wxColor( invisible_red, invisible_green, invisible_blue ),
											   (int)m_uiLineWidth, lineStyle ) );
#endif
				if( m_bFill )
				{
					a_DrawingDC.SetPen( wxPen( m_CurColor ) );
					a_DrawingDC.SetBrush( wxColor( m_CurColor ) );
#ifndef NOT_DRAW_UNVISIBLES
					if( !m_bIsVisible )
					{
						a_DrawingDC.SetPen( wxPen( wxColor( invisible_red, invisible_green, invisible_blue ) ) );
						a_DrawingDC.SetBrush( wxBrush( wxColor( invisible_red, invisible_green, invisible_blue ) ) );
					}
#endif
				}
				else
				{
					a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
				}

				// Draw ellipse.
				a_DrawingDC.DrawEllipse( g_getRectangleByPoints( drawingStartPoint, drawingEndPoint, 0.0 ) );

				// Restore old pen and brush.
				a_DrawingDC.SetPen( oldPen );
				a_DrawingDC.SetBrush( oldBrush );
			}
		}
	}

	GDTEditableDCElem::draw( a_DrawingDC );
}

} // namespace GDTEditor
