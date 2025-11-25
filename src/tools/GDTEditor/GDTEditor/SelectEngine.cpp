#include "SelectEngine.h"
#include "WorkingAreaWindow.h"
#include "CommandEngine.h"

namespace GDTEditor
{

// Default constructor.
SelectEngine::SelectEngine()
: m_bSelectIntersected( false )
{
}

// Copy constructor.
SelectEngine::SelectEngine( const SelectEngine &a_Obj )
: EditingEngine( a_Obj )
, m_bSelectIntersected( false )
{
	m_bSelectIntersected = a_Obj.m_bSelectIntersected;
}

// Destructor.
SelectEngine::~SelectEngine()
{
}

// Assignment operator.
SelectEngine&
SelectEngine::operator=( const SelectEngine &a_Obj )
{
	EditingEngine::operator=( a_Obj );
	m_bSelectIntersected = a_Obj.m_bSelectIntersected;

	return *this;
}

// Start working.
void
SelectEngine::start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	m_bIsCompleted = false;

	if( !m_pCommandEngine )
	{
		m_bIsCompleted = true;
		return;
	}

	// Set startup point.
	m_StartPoint = m_CurrentPoint = a_Point;
}

// Continue working.
void
SelectEngine::process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( m_bIsCompleted )
		return;

	// Save update rectangle before current point changing.
	wxRect updateRect = g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET );

	// Set current point.
	m_CurrentPoint = a_Point;

	// Join new update rectangle with old one.
	updateRect.Union( g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET ) );

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// End working.
void
SelectEngine::end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( m_bIsCompleted || !m_pCommandEngine )
	{
		interrupt();
		return;
	}

	ActionDataSelect actionDataSel;
	actionDataSel.setByCoordsSelectionChecker( true );

	// Set current point.
	m_CurrentPoint = a_Point;

	normalizeRectangle( m_StartPoint, m_CurrentPoint );

	// Create action data and call command to select controls.
	actionDataSel.setStartPoint( m_StartPoint );
	actionDataSel.setEndPoint( m_CurrentPoint );
	actionDataSel.setSelectIntersectedChecker( m_bSelectIntersected );
	actionDataSel.setKeyAccelerator( a_AccelData );
	actionDataSel.setWorkingArea( m_pWorkingArea );

	try
	{
		// Call command to select controls.
		m_pCommandEngine->runCommand( Select_Control_Command, &actionDataSel );
	}
	catch( ErrorProcessor er )
	{
	}

	// Set editing in complete mode.
	m_bIsCompleted = true;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, UPDATE_OFFSET ) );

	// Reset points.
	m_StartPoint = m_CurrentPoint = GDT_Edit_Point( 0.0, 0.0 );

	// Set focus on working area.
	if( m_pWorkingArea )
		m_pWorkingArea->SetFocusIgnoringChildren();
}

// Draw action during process.
void
SelectEngine::draw( wxDC &a_DrawingDC ) const
{
	if( m_bIsCompleted )
		return;

	// Do not draw rectangular or line control if distance between points is less than unusable distance.
	if( (fabs( m_StartPoint.x() - m_CurrentPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) ||
		(fabs( m_StartPoint.y() - m_CurrentPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
	{
		return;
	}

	// Draw rectangle.
	a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
#ifdef __WINDOWS__
	a_DrawingDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxDOT ) );
#else
	a_DrawingDC.SetPen( wxPen( wxColor( 0, 0, 0 ), 1, wxSHORT_DASH ) );
#endif
	wxRect drawingRect = g_getRectangleByPoints( m_StartPoint, m_CurrentPoint, 0.0 );
	a_DrawingDC.DrawRectangle( drawingRect.GetX(), drawingRect.GetY(),
							   drawingRect.GetWidth(), drawingRect.GetHeight() );
}

// Set intersected selection checker.
void
SelectEngine::setSelectIntersectedChecker( bool a_bSelectIntersected )
{
	m_bSelectIntersected = a_bSelectIntersected;
}

} // namespace GDTEditor
