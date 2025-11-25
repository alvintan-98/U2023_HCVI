#include "GridEngine.h"

namespace GDTEditor
{

// Default constructor.
GridEngine::GridEngine()
: m_GridSize( 20.0 )
, m_bSnapToGridChecker( true )
{
}

// Functions to manipulate with grid size.
void
GridEngine::setGridSize( GDT_EDIT_DOUBLE a_GridSize )
{
	m_GridSize = a_GridSize;
	if( g_roundToInt( m_GridSize ) <= 0 )
		m_bSnapToGridChecker = false;
	else
		m_bSnapToGridChecker = true;
}

GDT_EDIT_DOUBLE
GridEngine::getGridSize() const
{
	return m_GridSize;
}

// Functions to manipulate with snap to grid checker.
void
GridEngine::setSnapToGridChecker( bool a_bSnapToGridChecker )
{
	m_bSnapToGridChecker = a_bSnapToGridChecker;
}

bool
GridEngine::getSnapToGridChecker() const
{
	return m_bSnapToGridChecker;
}

// Snapping to grid.
GDT_Edit_Point
GridEngine::snapToGrid( const GDT_Edit_Point &a_Point )
{
	if( !m_bSnapToGridChecker )
		return a_Point;

	GDT_Edit_Point retPoint;

	// Convert grid size to integer.
	GDT_EDIT_INT gridSize = g_roundToInt( m_GridSize );

	if( gridSize <= 0 )
		return a_Point;

	// Convert point to integer.
	GDT_EDIT_INT coordX = g_roundToInt( a_Point.x() );
	GDT_EDIT_INT coordY = g_roundToInt( a_Point.y() );

	// Snap to grid.
	retPoint.x() = snapCoordToGrid( coordX, gridSize );
	retPoint.y() = snapCoordToGrid( coordY, gridSize );

	return retPoint;
}

// Snap coordinate to grid.
GDT_EDIT_INT
GridEngine::snapCoordToGrid( GDT_EDIT_INT a_Coord, GDT_EDIT_INT a_GridSize )
{
	// Get grid division size.
	int iDivSize = a_Coord / a_GridSize;

	// Get grid snapping value.
	int iGridSnappingValue = a_Coord % a_GridSize;

	// Snap to grid.
	if( iGridSnappingValue >= (a_GridSize / 2) )
		++iDivSize;

	return (iDivSize * a_GridSize);
}

} // namespace GDTEditor
