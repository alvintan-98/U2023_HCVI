#include "EditEdgeEngine.h"
#include "CommandEngine.h"
#include "WorkingAreaWindow.h"

namespace GDTEditor
{

// Default constructor.
EditEdgeEngine::EditEdgeEngine()
: m_pCurrObject( GDT_NULL )
, m_ObjectStartPoint( 0.0, 0.0 )
, m_ObjectEndPoint( 0.0, 0.0 )
, m_ShiftPoint( 0.0, 0.0 )
{
}

// Copy constructor.
EditEdgeEngine::EditEdgeEngine( const EditEdgeEngine &a_Obj )
: EditingEngine( a_Obj )
, m_pCurrObject( GDT_NULL )
, m_ObjectStartPoint( 0.0, 0.0 )
, m_ObjectEndPoint( 0.0, 0.0 )
, m_ShiftPoint( 0.0, 0.0 )
{
	m_pCurrObject = a_Obj.m_pCurrObject;
	m_ObjectStartPoint = a_Obj.m_ObjectStartPoint;
	m_ObjectEndPoint = a_Obj.m_ObjectEndPoint;
}

// Destructor.
EditEdgeEngine::~EditEdgeEngine()
{
}

// Assignment operator.
EditEdgeEngine&
EditEdgeEngine::operator=( const EditEdgeEngine &a_Obj )
{
	EditingEngine::operator=( a_Obj );
	m_pCurrObject = a_Obj.m_pCurrObject;
	m_ObjectStartPoint = a_Obj.m_ObjectStartPoint;
	m_ObjectEndPoint = a_Obj.m_ObjectEndPoint;
	m_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 );

	return *this;
}

// Start working.
void
EditEdgeEngine::start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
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

	// Save object points.
	m_OriginalObjectStartPoint = m_ObjectStartPoint;
	m_OriginalObjectEndPoint = m_ObjectEndPoint;

	// Set points.
	m_StartPoint = a_Point;

	// Check editing point.
	switch( m_EdgeType )
	{
	case top_edge:
		m_StartPoint.y() = m_ObjectStartPoint.y();
		break;

	case bottom_edge:
		m_StartPoint.y() = m_ObjectEndPoint.y();
		break;

	case left_edge:
		m_StartPoint.x() = m_ObjectStartPoint.x();
		break;

	case right_edge:
		m_StartPoint.x() = m_ObjectEndPoint.x();
		break;

	case line_edge:
		m_StartPoint = a_Point;
		break;

	default:
		m_bIsCompleted = true;
		return;
	}
	m_CurrentPoint = m_StartPoint;

	// Set resizing mode.
	m_pCurrObject->setResizingMode( true );
}

// Continue working.
void
EditEdgeEngine::process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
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

	// Set shift point.
	m_ShiftPoint = m_CurrentPoint - m_StartPoint;

	// Restore object points.
	m_ObjectStartPoint = m_OriginalObjectStartPoint;
	m_ObjectEndPoint = m_OriginalObjectEndPoint;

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
EditEdgeEngine::end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData )
{
	if( !m_pCurrObject || m_bIsCompleted || !m_pCommandEngine )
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

	// Set shift point.
	m_ShiftPoint = m_CurrentPoint - m_StartPoint;

	// Restore object points.
	m_ObjectStartPoint = m_OriginalObjectStartPoint;
	m_ObjectEndPoint = m_OriginalObjectEndPoint;

	// Set correct object point based on selected vertex type.
	setCorrectObjectPoints();

/*
	// Set cursor position.
	if( m_pWorkingArea )
		m_pWorkingArea->WarpPointer( g_roundToInt( m_CurrentPoint.x() ),
									 g_roundToInt( m_CurrentPoint.y() ) );
*/

	// If control is rectangular normalize rectangle coordinates.
	if( m_pCurrObject->getRectangularShapeChecker() ||
		m_pCurrObject->getChangeableWidthChecker() ||
		m_pCurrObject->getChangeableHeightChecker() )
	{
		normalizeRectangle( m_ObjectStartPoint, m_ObjectEndPoint );
	}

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
EditEdgeEngine::interrupt()
{
	// Unset resizing mode.
	if( m_pCurrObject )
		m_pCurrObject->setResizingMode( false );

	m_pCurrObject = GDT_NULL;

	// Set start point as minimal of both points.
	m_StartPoint.x() = gdt_edit_min( m_ObjectStartPoint.x(), m_OriginalObjectStartPoint.x() );
	m_StartPoint.y() = gdt_edit_min( m_ObjectStartPoint.y(), m_OriginalObjectStartPoint.y() );

	// Set current point as maximal of both points.
	m_CurrentPoint.x() = gdt_edit_max( m_ObjectEndPoint.x(), m_OriginalObjectEndPoint.x() );
	m_CurrentPoint.y() = gdt_edit_max( m_ObjectEndPoint.y(), m_OriginalObjectEndPoint.y() );

	EditingEngine::interrupt();
}

// Draw action during process.
void
EditEdgeEngine::draw( wxDC &a_DrawingDC ) const
{
	if( !m_pCurrObject || m_bIsCompleted )
		return;

	// Do not draw rectangular or line control if distance between points is less than unusable distance.
	if( (m_ObjectStartPoint.x() == m_ObjectEndPoint.x()) &&
		(m_ObjectStartPoint.y() == m_ObjectEndPoint.y()) )
	{
		return;
	}

	if( m_pCurrObject->getRectangularShapeChecker() ||
		m_pCurrObject->getChangeableWidthChecker() ||
		m_pCurrObject->getChangeableHeightChecker() )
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

// Set correct object point based on selected edge type.
void
EditEdgeEngine::setCorrectObjectPoints()
{
	// Check editing point.
	switch( m_EdgeType )
	{
	case top_edge:
		m_ObjectStartPoint.y() += m_ShiftPoint.y();
		break;

	case bottom_edge:
		m_ObjectEndPoint.y() += m_ShiftPoint.y();
		break;

	case left_edge:
		m_ObjectStartPoint.x() += m_ShiftPoint.x();
		break;

	case right_edge:
		m_ObjectEndPoint.x() += m_ShiftPoint.x();
		break;

	case line_edge:
		m_ObjectStartPoint += m_ShiftPoint;
		m_ObjectEndPoint += m_ShiftPoint;
		break;

	default:
		interrupt();
		return;
	}
}

} // namespace GDTEditor
