#include "GDTEditableElemBox.h"

#include "wx/dcclient.h"

namespace GDTEditor
{

#define BOX_SELECTION_MARGIN			10

// Default constructor.
GDTEditableElemBox::GDTEditableElemBox()
: GDTEditableDCElem()
{
	m_bRectangularShapeChecker = true;
}

// Copy constructor.
GDTEditableElemBox::GDTEditableElemBox( const GDTEditableElemBox &a_Obj )
: GDTEditableDCElem( a_Obj )
{
}

// Destructor.
GDTEditableElemBox::~GDTEditableElemBox()
{
}

// Assignment operator.
GDTEditableElemBox&
GDTEditableElemBox::operator=( const GDTEditableElemBox &a_Obj )
{
	GDTEditableDCElem::operator=( a_Obj );

	return *this;
}

// Draw GDT control.
void
GDTEditableElemBox::draw( wxDC &a_DrawingDC, bool a_bSelected, const GDT_Edit_Point &a_ShiftPoint ) const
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

				// Draw rectangle.
				// Do not remove.
				// a_DrawingDC.DrawRectangle( g_getRectangleByPoints( drawingStartPoint, drawingEndPoint, 0.0 ) );

				// TODO: Strange code to synchronize size with old project.
				a_DrawingDC.DrawRectangle( g_getRectangleByPoints( drawingStartPoint, drawingEndPoint + 1, 0.0 ) );
				// End TODO:

				// Restore old pen and brush.
				a_DrawingDC.SetPen( oldPen );
				a_DrawingDC.SetBrush( oldBrush );
			}
		}
	}

	GDTEditableDCElem::draw( a_DrawingDC );
}

// Check if given point over object area.
bool
GDTEditableElemBox::isPointOnObject( const GDT_Edit_Point &a_Point,
									 bool a_bCalculateMargins,
									 bool a_bForSelection ) const
{
	GDT_Edit_Point startPoint = m_StartCoords;
	GDT_Edit_Point endPoint = m_EndCoords;

	if( a_bCalculateMargins )
		getSelectedRect( startPoint, endPoint );

	//*
	//if( a_bForSelection )
	{
		GDT_Edit_Point startPointIn = startPoint + BOX_SELECTION_MARGIN;
		GDT_Edit_Point endPointIn = endPoint - BOX_SELECTION_MARGIN;
		GDT_Edit_Point startPointOut = startPoint - BOX_SELECTION_MARGIN;
		GDT_Edit_Point endPointOut = endPoint + BOX_SELECTION_MARGIN;
		return (isRectangleContainsPoint( a_Point, startPointOut, endPointOut ) &&
				!isRectangleContainsPoint( a_Point, startPointIn, endPointIn ));
	}
	/*/
	GDT_Edit_Point startPointIn = startPoint + BOX_SELECTION_MARGIN;
	GDT_Edit_Point endPointIn = endPoint - BOX_SELECTION_MARGIN;
	GDT_Edit_Point startPointOut = startPoint;
	GDT_Edit_Point endPointOut = endPoint;
	if( a_bForSelection )
	{
		startPointOut -= BOX_SELECTION_MARGIN;
		endPointOut += BOX_SELECTION_MARGIN;
	}
		return (isRectangleContainsPoint( a_Point, startPointOut, endPointOut ) &&
				!isRectangleContainsPoint( a_Point, startPointIn, endPointIn ));
	//*/

	return isRectangleContainsPoint( a_Point, startPoint, endPoint );
}

} // namespace GDTEditor
