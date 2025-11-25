#include "EditVertexEngine.h"
#include "CommandEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Default constructor.
EditVertexEngine::EditVertexEngine()
: m_pCurrObject( GDT_NULL )
, m_ObjectStartPoint( 0.0, 0.0 )
, m_ObjectEndPoint( 0.0, 0.0 )
{
}

// Copy constructor.
EditVertexEngine::EditVertexEngine( const EditVertexEngine &a_Obj )
: EditingEngine( a_Obj )
, m_pCurrObject( GDT_NULL )
, m_ObjectStartPoint( 0.0, 0.0 )
, m_ObjectEndPoint( 0.0, 0.0 )
{
	m_pCurrObject = a_Obj.m_pCurrObject;
	m_ObjectStartPoint = a_Obj.m_ObjectStartPoint;
	m_ObjectEndPoint = a_Obj.m_ObjectEndPoint;
}

// Destructor.
EditVertexEngine::~EditVertexEngine()
{
}

// Assignment operator.
EditVertexEngine&
EditVertexEngine::operator=( const EditVertexEngine &a_Obj )
{
	EditingEngine::operator=( a_Obj );
	m_pCurrObject = a_Obj.m_pCurrObject;
	m_ObjectStartPoint = a_Obj.m_ObjectStartPoint;
	m_ObjectEndPoint = a_Obj.m_ObjectEndPoint;

	return *this;
}

// Start working.
void
EditVertexEngine::start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	m_bIsCompleted = false;

	// Get current editable object.
	if( (m_EditingObjectsCont.size() != 1) || !m_pCommandEngine )
	{
		m_bIsCompleted = true;
		return;
	}

	m_pCurrObject = *(m_EditingObjectsCont.begin());
	if( !m_pCurrObject )
	{
		m_bIsCompleted = true;
		return;
	}

	// Set object points.
	m_ObjectStartPoint = m_pCurrObject->getStartCoords();
	m_ObjectEndPoint = m_pCurrObject->getEndCoords();

	// Set resizing mode.
	m_pCurrObject->setResizingMode( true );
}

// Continue working.
void
EditVertexEngine::process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( !m_pCurrObject || m_bIsCompleted )
	{
		interrupt();
		return;
	}

	// Save update rectangle before current point changing.
	wxRect updateRect = g_getRectangleByPoints( m_ObjectStartPoint, m_ObjectEndPoint, UPDATE_OFFSET );

	GDT_Edit_Point oldCurrentPoint = m_CurrentPoint;

	// Set current point.
	m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );

	// Set correct object point based on selected vertex type.
	setCorrectObjectPoints();

/*
	// Set cursor position.
	if( m_pWorkingArea )
		m_pWorkingArea->WarpPointer( g_roundToInt( m_CurrentPoint.x() ),
									 g_roundToInt( m_CurrentPoint.y() ) );
*/

	// Join new update rectangle with old one.
	updateRect.Union( g_getRectangleByPoints( m_ObjectStartPoint, m_ObjectEndPoint, UPDATE_OFFSET ) );

	if( (oldCurrentPoint - m_CurrentPoint) == GDT_Edit_Point( 0.0, 0.0 ) )
		return;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( updateRect );
}

// End working.
void
EditVertexEngine::end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( !m_pCurrObject || m_bIsCompleted )
	{
		interrupt();
		return;
	}

#ifdef End_With_Shift
	// Set current point.
	m_CurrentPoint = a_Point;

	// Snap to grid.
	if( m_pGridEngine && (m_pGridEngine->getSnapToGridChecker() && ((a_AccelData & Accel_Shift) != Accel_Shift)) )
		m_CurrentPoint = m_pGridEngine->snapToGrid( m_CurrentPoint );
#endif

/*
	// If start and end positions are very closely interrupt creating process.
	if( (fabs( m_ObjectStartPoint.x() - m_ObjectEndPoint.x() ) <= MOUSE_UNUSABLE_DISTANCE) &&
		(fabs( m_ObjectStartPoint.y() - m_ObjectEndPoint.y() ) <= MOUSE_UNUSABLE_DISTANCE) )
	{
		interrupt();
		return;
	}
*/

	// Set correct object point based on selected vertex type.
	setCorrectObjectPoints();

/*
	// Set cursor position.
	if( m_pWorkingArea )
		m_pWorkingArea->WarpPointer( g_roundToInt( m_CurrentPoint.x() ),
									 g_roundToInt( m_CurrentPoint.y() ) );
*/

	// If control is rectangular normalize rectangle coordinates.
	if( m_pCurrObject->getRectangularShapeChecker() )
		normalizeRectangle( m_ObjectStartPoint, m_ObjectEndPoint );

	// Create action data and call command to add control.
	GDTEditableObjectsCont_t editableObjectsCont;
	editableObjectsCont.push_back( m_pCurrObject );
	ActionData actionData;
	actionData.setStartPoint( m_ObjectStartPoint );
	actionData.setEndPoint( m_ObjectEndPoint );
	actionData.setWorkingArea( m_pWorkingArea );
	actionData.setEditableObjectsContainer( editableObjectsCont );

	try
	{
		// Call command to add editable control.
		m_pCommandEngine->runCommand( ChangeCoords_Control_Command, &actionData );
	}
	catch( ErrorProcessor er )
	{
	}

	editableObjectsCont.clear();

	// Unset resizing mode.
	m_pCurrObject->setResizingMode( false );

	m_pCurrObject = GDT_NULL;

	// Set editing in complete mode.
	m_bIsCompleted = true;

	// Update view.
	if( m_pWorkingArea )
		m_pWorkingArea->RefreshRect( g_getRectangleByPoints( m_ObjectStartPoint, m_ObjectEndPoint, UPDATE_OFFSET ) );

	// Reset points.
	m_ObjectStartPoint = m_ObjectEndPoint = GDT_Edit_Point( 0.0, 0.0 );
	m_StartPoint = m_CurrentPoint = GDT_Edit_Point( 0.0, 0.0 );
}

// Interrupt working.
void
EditVertexEngine::interrupt()
{
	// Unset resizing mode.
	if( m_pCurrObject )
	{
		m_pCurrObject->setResizingMode( false );

		// Set start point as minimal of both points.
		m_StartPoint.x() = gdt_edit_min( m_ObjectStartPoint.x(), m_pCurrObject->getStartCoords().x() );
		m_StartPoint.y() = gdt_edit_min( m_ObjectStartPoint.y(), m_pCurrObject->getStartCoords().y() );

		// Set current point as maximal of both points.
		m_CurrentPoint.x() = gdt_edit_max( m_ObjectEndPoint.x(), m_pCurrObject->getEndCoords().x() );
		m_CurrentPoint.y() = gdt_edit_max( m_ObjectEndPoint.y(), m_pCurrObject->getEndCoords().y() );
	}

	m_pCurrObject = GDT_NULL;

	EditingEngine::interrupt();
}

// Draw action during process.
void
EditVertexEngine::draw( wxDC &a_DrawingDC ) const
{
	if( !m_pCurrObject || m_bIsCompleted || m_pCurrObject->getConstantSizeChecker() )
		return;

	// Do not draw rectangular or line control if distance between points is less than unusable distance.
	if( (m_ObjectStartPoint.x() == m_ObjectEndPoint.x()) &&
		(m_ObjectStartPoint.y() == m_ObjectEndPoint.y()) )
	{
		return;
	}

	if( m_pCurrObject->getRectangularShapeChecker() )
	{
		if( (m_ObjectStartPoint.x() == m_ObjectEndPoint.x()) ||
			(m_ObjectStartPoint.y() == m_ObjectEndPoint.y()) )
		{
			return;
		}

		// Draw rectangle.
		a_DrawingDC.SetBrush( *wxTRANSPARENT_BRUSH );
		wxRect drawingRect = g_getRectangleByPoints( m_ObjectStartPoint, m_ObjectEndPoint, 0.0 );
		// Draw circle if circular shape checker in true.
		if( m_pCurrObject->getCircularShapeChecker() )
			a_DrawingDC.DrawEllipse( drawingRect.GetX(), drawingRect.GetY(),
									 drawingRect.GetWidth(), drawingRect.GetHeight() );
		else
			a_DrawingDC.DrawRectangle( drawingRect.GetX(), drawingRect.GetY(),
									   drawingRect.GetWidth(), drawingRect.GetHeight() );
	}
	else
	{
		// Draw line.
		a_DrawingDC.DrawLine( m_ObjectStartPoint, m_ObjectEndPoint );
	}
}

// Set correct object point based on selected vertex type.
void
EditVertexEngine::setCorrectObjectPoints()
{
	// Check editing point.
	switch( m_VertexType )
	{
	case top_left_vertex:
		m_ObjectStartPoint = m_CurrentPoint;
		break;

	case bottom_left_vertex:
		m_ObjectEndPoint.y() = m_CurrentPoint.y();
		m_ObjectStartPoint.x() = m_CurrentPoint.x();
		break;

	case top_right_vertex:
		m_ObjectStartPoint.y() = m_CurrentPoint.y();
		m_ObjectEndPoint.x() = m_CurrentPoint.x();
		break;

	case bottom_right_vertex:
		m_ObjectEndPoint = m_CurrentPoint;
		break;

	case line_start_vertex:
		m_ObjectStartPoint = m_CurrentPoint;
		break;

	case line_end_vertex:
		m_ObjectEndPoint = m_CurrentPoint;
		break;

	default:
		interrupt();
		return;
	}
}

} // namespace GDTEditor
