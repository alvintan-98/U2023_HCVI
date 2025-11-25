#include "GDTEditableElemLine.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableElemLine::GDTEditableElemLine()
: GDTEditableDCElem()
{
}

// Copy constructor.
GDTEditableElemLine::GDTEditableElemLine( const GDTEditableElemLine &a_Obj )
: GDTEditableDCElem( a_Obj )
{
}

// Destructor.
GDTEditableElemLine::~GDTEditableElemLine()
{
}

// Assignment operator.
GDTEditableElemLine&
GDTEditableElemLine::operator=( const GDTEditableElemLine &a_Obj )
{
	GDTEditableDCElem::operator=( a_Obj );

	return *this;
}

// Draw GDT control.
void
GDTEditableElemLine::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
{
#ifdef NOT_DRAW_UNVISIBLES
	if( m_bIsVisible )
#endif
	{
		if( !a_bSelected )
		{
			if( !m_bResizingMode )
			{
				// Save old pen.
				wxPen oldPen = a_DrawingDC.GetPen();

				GDT_Edit_Point drawingStartPoint = m_StartCoords;
				GDT_Edit_Point drawingEndPoint = m_EndCoords;

				// Use shift point if it is necessary.
				if( a_ShiftPoint != GDT_Edit_Point( 0.0, 0.0 ) )
				{
					drawingStartPoint += a_ShiftPoint;
					drawingEndPoint += a_ShiftPoint;
				}

				// Set custom pen.
				Line_Style lineStyle = m_LineStyle;
				if( m_LineStyle == no_style )
					lineStyle = solid_style;
				a_DrawingDC.SetPen( wxPen( m_CurColor, (int)m_uiLineWidth, lineStyle ) );
				if( m_bIsSelected && !m_bMovingMode )
					a_DrawingDC.SetPen( wxPen( wxColor( selected_red, selected_green, selected_blue ),
											   (int)m_uiLineWidth, lineStyle ) );
#ifndef NOT_DRAW_UNVISIBLES
				if( !m_bIsVisible )
					a_DrawingDC.SetPen( wxPen( wxColor( invisible_red, invisible_green, invisible_blue ),
										(int)m_uiLineWidth, lineStyle ) );
#endif

				// Draw line.
				a_DrawingDC.DrawLine( drawingStartPoint, drawingEndPoint );

				// Restore old pen.
				a_DrawingDC.SetPen( oldPen );
			}
		}
	}

	GDTEditableDCElem::draw( a_DrawingDC );
}

} // namespace GDTEditor
