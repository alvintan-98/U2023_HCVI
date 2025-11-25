#include "GDTEditableObjectGeometry.h"

//#define REGION_CALCULATION

#ifdef REGION_CALCULATION
#include "wx/region.h"
#endif

namespace GDTEditor
{

// Default constructor.
GDTEditableObjectGeometry::GDTEditableObjectGeometry()
: m_StartCoords( 0.0, 0.0 )
, m_EndCoords( 0.0, 0.0 )
, m_bHasObject( false )
, m_bHasSubContols( false )
, m_bConstantSizeChecker( false )
, m_bRectangularShapeChecker( false )
, m_bCircularShapeChecker( false )
, m_bDotShapeChecker( false )
, m_bChangeableHeightChecker( false )
, m_bChangeableWidthChecker( false )
, m_bCenteredShapeChecker( false )
, m_ShiftPoint( 0.0, 0.0 )
, m_Width( 0.0 )
, m_Height( 0.0 )
{
}

// Copy constructor.
GDTEditableObjectGeometry::GDTEditableObjectGeometry( const GDTEditableObjectGeometry &a_Obj )
: m_StartCoords( 0.0, 0.0 )
, m_EndCoords( 0.0, 0.0 )
, m_bHasObject( false )
, m_bHasSubContols( false )
, m_bConstantSizeChecker( false )
, m_bRectangularShapeChecker( false )
, m_bCircularShapeChecker( false )
, m_bDotShapeChecker( false )
, m_bChangeableHeightChecker( false )
, m_bChangeableWidthChecker( false )
, m_bCenteredShapeChecker( false )
, m_ShiftPoint( 0.0, 0.0 )
, m_Width( 0.0 )
, m_Height( 0.0 )
{
	m_StartCoords = a_Obj.m_StartCoords;
	m_EndCoords = a_Obj.m_EndCoords;
	m_bHasObject = a_Obj.m_bHasObject;
	m_bHasSubContols = a_Obj.m_bHasSubContols;
	m_bConstantSizeChecker = a_Obj.m_bConstantSizeChecker;
	m_bRectangularShapeChecker = a_Obj.m_bRectangularShapeChecker;
	m_bCircularShapeChecker = a_Obj.m_bCircularShapeChecker;
	m_bDotShapeChecker = a_Obj.m_bDotShapeChecker;
	m_bChangeableHeightChecker = a_Obj.m_bChangeableHeightChecker;
	m_bChangeableWidthChecker = a_Obj.m_bChangeableWidthChecker;
	m_bCenteredShapeChecker = a_Obj.m_bCenteredShapeChecker;
	m_ShiftPoint = a_Obj.m_ShiftPoint;
	m_Width = a_Obj.m_Width;
	m_Height = a_Obj.m_Height;
}

// Destructor.
GDTEditableObjectGeometry::~GDTEditableObjectGeometry()
{
}

// Assignment operator.
GDTEditableObjectGeometry&
GDTEditableObjectGeometry::operator=( const GDTEditableObjectGeometry &a_Obj )
{
	m_StartCoords = a_Obj.m_StartCoords;
	m_EndCoords = a_Obj.m_EndCoords;
	m_bHasObject = a_Obj.m_bHasObject;
	m_bHasSubContols = a_Obj.m_bHasSubContols;
	m_bConstantSizeChecker = a_Obj.m_bConstantSizeChecker;
	m_bRectangularShapeChecker = a_Obj.m_bRectangularShapeChecker;
	m_bCircularShapeChecker = a_Obj.m_bCircularShapeChecker;
	m_bDotShapeChecker = a_Obj.m_bDotShapeChecker;
	m_bChangeableHeightChecker = a_Obj.m_bChangeableHeightChecker;
	m_bChangeableWidthChecker = a_Obj.m_bChangeableWidthChecker;
	m_bCenteredShapeChecker = a_Obj.m_bCenteredShapeChecker;
	m_ShiftPoint = a_Obj.m_ShiftPoint;
	m_Width = a_Obj.m_Width;
	m_Height = a_Obj.m_Height;

	return *this;
}

// For coordinates.
void
GDTEditableObjectGeometry::setStartCoords( const GDT_Edit_Point &a_StartCoords )
{
	m_StartCoords = a_StartCoords;

	if( m_bCenteredShapeChecker )
		m_StartCoords -= m_ShiftPoint;

	if( m_bConstantSizeChecker )
	{
		m_StartCoords -= m_ShiftPoint;
		if( !m_bChangeableWidthChecker )
			m_EndCoords.x() = m_StartCoords.x() + m_Width;
		if( !m_bChangeableHeightChecker )
			m_EndCoords.y() = m_StartCoords.y() + m_Height;
	}

	m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
	m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
}

void
GDTEditableObjectGeometry::setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY )
{
	m_StartCoords = GDT_Edit_Point( a_StartCoordX, a_StartCoordY );

	if( m_bCenteredShapeChecker )
		m_StartCoords -= m_ShiftPoint;

	if( m_bConstantSizeChecker )
	{
		m_StartCoords -= m_ShiftPoint;
		if( !m_bChangeableWidthChecker )
			m_EndCoords.x() = m_StartCoords.x() + m_Width;
		if( !m_bChangeableHeightChecker )
			m_EndCoords.y() = m_StartCoords.y() + m_Height;
	}

	m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
	m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
}

GDT_Edit_Point
GDTEditableObjectGeometry::getStartCoords() const
{
	if( m_bCenteredShapeChecker )
		return GDT_Edit_Point( m_StartCoords + m_ShiftPoint );

	return m_StartCoords;
}

void
GDTEditableObjectGeometry::setX1( GDT_EDIT_DOUBLE a_X1 )
{
	m_StartCoords.x() = a_X1;

	if( m_bCenteredShapeChecker )
		m_StartCoords.x() -= m_ShiftPoint.x();

	if( m_bConstantSizeChecker )
	{
		m_StartCoords.x() -= m_ShiftPoint.x();
		if( !m_bChangeableWidthChecker )
			m_EndCoords.x() = m_StartCoords.x() + m_Width;
	}

	m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getX1() const
{
	if( m_bCenteredShapeChecker )
		return (m_StartCoords.x() + m_ShiftPoint.x());

	return m_StartCoords.x();
}

void
GDTEditableObjectGeometry::setY1( GDT_EDIT_DOUBLE a_Y1 )
{
	m_StartCoords.y() = a_Y1;

	if( m_bCenteredShapeChecker )
		m_StartCoords.y() -= m_ShiftPoint.y();

	if( m_bConstantSizeChecker )
	{
		m_StartCoords.y() -= m_ShiftPoint.y();
		if( !m_bChangeableHeightChecker )
			m_EndCoords.y() = m_StartCoords.y() + m_Height;
	}

	m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getY1() const
{
	if( m_bCenteredShapeChecker )
		return (m_StartCoords.y() + m_ShiftPoint.y());

	return m_StartCoords.y();
}

void
GDTEditableObjectGeometry::setEndCoords( const GDT_Edit_Point &a_EndCoords )
{
	if( !m_bConstantSizeChecker )
	{
		m_EndCoords = a_EndCoords;
		m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
		m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
	}
	if( m_bChangeableHeightChecker )
	{
		m_EndCoords.y() = a_EndCoords.y();
		m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
	}
	if( m_bChangeableWidthChecker )
	{
		m_EndCoords.x() = a_EndCoords.x();
		m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
	}
}

void
GDTEditableObjectGeometry::setEndCoords( GDT_EDIT_DOUBLE a_EndCoordX, GDT_EDIT_DOUBLE a_EndCoordY )
{
	if( !m_bConstantSizeChecker )
	{
		m_EndCoords = GDT_Edit_Point( a_EndCoordX, a_EndCoordY );
		m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
		m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
	}
	if( m_bChangeableHeightChecker )
	{
		m_EndCoords.y() = a_EndCoordY;
		m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
	}
	if( m_bChangeableWidthChecker )
	{
		m_EndCoords.x() = a_EndCoordX;
		m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
	}
}

GDT_Edit_Point
GDTEditableObjectGeometry::getEndCoords() const
{
	return m_EndCoords;
}

void
GDTEditableObjectGeometry::setX2( GDT_EDIT_DOUBLE a_X2 )
{
	if( !m_bConstantSizeChecker || m_bChangeableWidthChecker )
	{
		m_EndCoords.x() = a_X2;
		m_Width = fabs( m_StartCoords.x() - m_EndCoords.x() );
	}
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getX2() const
{
	return m_EndCoords.x();
}

void
GDTEditableObjectGeometry::setY2( GDT_EDIT_DOUBLE a_Y2 )
{
	if( !m_bConstantSizeChecker || m_bChangeableHeightChecker )
	{
		m_EndCoords.y() = a_Y2;
		m_Height = fabs( m_StartCoords.y() - m_EndCoords.y() );
	}
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getY2() const
{
	return m_EndCoords.y();
}

// For size.
void
GDTEditableObjectGeometry::setWidth( GDT_EDIT_DOUBLE a_Width )
{
	if( !m_bConstantSizeChecker || m_bChangeableWidthChecker )
	{
		m_EndCoords.x() = m_StartCoords.x() + a_Width;
		m_Width = a_Width;
	}
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getWidth() const
{
	return fabs( m_EndCoords.x() - m_StartCoords.x() );
}

void
GDTEditableObjectGeometry::setHeight( GDT_EDIT_DOUBLE a_Height )
{
	if( !m_bConstantSizeChecker || m_bChangeableHeightChecker )
	{
		m_EndCoords.y() = m_StartCoords.y() + a_Height;
		m_Height = a_Height;
	}
}

GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::getHeight() const
{
	return fabs( m_EndCoords.y() - m_StartCoords.y() );
}

// Change coordinates.
void
GDTEditableObjectGeometry::increaseCoords( const GDT_Edit_Point &a_StepSize )
{
	m_StartCoords += a_StepSize;
	m_EndCoords += a_StepSize;
}

void
GDTEditableObjectGeometry::increaseCoords( GDT_EDIT_DOUBLE a_StepSize )
{
	m_StartCoords += a_StepSize;
	m_EndCoords += a_StepSize;
}

// For object existing checker.
bool
GDTEditableObjectGeometry::getObjectChecker() const
{
	return m_bHasObject;
}

// For size checker.
bool
GDTEditableObjectGeometry::getConstantSizeChecker() const
{
	return m_bConstantSizeChecker;
}

// For rectangular shape checker.
bool
GDTEditableObjectGeometry::getRectangularShapeChecker() const
{
	return m_bRectangularShapeChecker;
}

// For circular shape checker.
bool
GDTEditableObjectGeometry::getCircularShapeChecker() const
{
	return m_bCircularShapeChecker;
}

// For changeable height checker.
bool
GDTEditableObjectGeometry::getChangeableHeightChecker() const
{
	return m_bChangeableHeightChecker;
}

// For changeable width checker.
bool
GDTEditableObjectGeometry::getChangeableWidthChecker() const
{
	return m_bChangeableWidthChecker;
}

// For centered shape checker.
bool
GDTEditableObjectGeometry::getCenteredShapeChecker() const
{
	return m_bCenteredShapeChecker;
}

// Check if given point over object area.
bool
GDTEditableObjectGeometry::isPointOnObject( const GDT_Edit_Point &a_Point,
										   bool a_bCalculateMargins,
										   bool a_bForSelection ) const
{
	// Check object type and based on it check point with rectangle or with line.
	if( m_bConstantSizeChecker || m_bRectangularShapeChecker )
	{
		if( a_bCalculateMargins )
		{
			GDT_Edit_Point startPoint;
			GDT_Edit_Point endPoint;
			getSelectedRect( startPoint, endPoint );
			return isRectangleContainsPoint( a_Point, startPoint, endPoint );
		}
		else
		{
			return isRectangleContainsPoint( a_Point, m_StartCoords, m_EndCoords );
		}
	}
	else
	{
		return isPointOverLine( a_Point, m_StartCoords, m_EndCoords, EDGE_SEARCHING_REGION * 2 );
	}

	return false;
}

// Check if given point over some vertex.
/*
	Function returns the type of found vertex and additional information
	about position of point relative object.
*/
bool
GDTEditableObjectGeometry::isPointOnVertex( const GDT_Edit_Point &a_Point,
										    GDT_Edit_Point &a_FoundPoint,
										    VertexType &a_VertexType,
											bool &a_bIsOnObject ) const
{
	if( m_bConstantSizeChecker )
		return false;

	// Check if object contains checking vertex.
	a_bIsOnObject = isPointOnObject( a_Point, true );

	if( /*m_bConstantSizeChecker || */m_bRectangularShapeChecker )
	{
		// Prepare object coordinates.
		GDT_Edit_Point startPoint;
		GDT_Edit_Point endPoint;
		getSelectedRect( startPoint, endPoint );
		GDT_Edit_Point topLeft = startPoint;
		GDT_Edit_Point topRight = GDT_Edit_Point( endPoint.x(), startPoint.y() );
		GDT_Edit_Point bottomRight = endPoint;
		GDT_Edit_Point bottomLeft = GDT_Edit_Point( startPoint.x(), endPoint.y() );

		// Check object top left point.
		if( isRectangleContainsPoint( a_Point,
									  topLeft - VERTEX_SEARCHING_REGION,
									  topLeft + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = topLeft;
			a_VertexType = top_left_vertex;
			return true;
		}
		// Check object top right point.
		else if( isRectangleContainsPoint( a_Point,
										   topRight - VERTEX_SEARCHING_REGION,
										   topRight + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = topRight;
			a_VertexType = top_right_vertex;
			return true;
		}
		// Check object bottom right point.
		else if( isRectangleContainsPoint( a_Point,
										   bottomRight - VERTEX_SEARCHING_REGION,
										   bottomRight + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = bottomRight;
			a_VertexType = bottom_right_vertex;
			return true;
		}
		// Check object bottom left point.
		else if( isRectangleContainsPoint( a_Point,
										   bottomLeft - VERTEX_SEARCHING_REGION,
										   bottomLeft + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = bottomLeft;
			a_VertexType = bottom_left_vertex;
			return true;
		}
	}
	else
	{
		// Check line start point.
		if( isRectangleContainsPoint( a_Point,
									  m_StartCoords - VERTEX_SEARCHING_REGION,
									  m_StartCoords + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = m_StartCoords;
			a_VertexType = line_start_vertex;
			return true;
		}
		// Check line end point.
		else if( isRectangleContainsPoint( a_Point,
										   m_EndCoords - VERTEX_SEARCHING_REGION,
										   m_EndCoords + VERTEX_SEARCHING_REGION ) )
		{
			a_FoundPoint = m_EndCoords;
			a_VertexType = line_end_vertex;
			return true;
		}
	}

	return false;
}

// Check if given point over some edge.
/*
	Function returns the type of found edge and additional information
	about position of point relative object.
*/
bool
GDTEditableObjectGeometry::isPointOnEdge( const GDT_Edit_Point &a_Point,
										  GDT_Edit_Point &a_StartFoundPoint,
										  GDT_Edit_Point &a_EndFoundPoint,
										  EdgeType &a_EdgeType,
										  bool &a_bIsOnObject ) const
{
	if( m_bConstantSizeChecker && !m_bChangeableWidthChecker && !m_bChangeableHeightChecker )
		return false;

	// Check if object contains checking vertex.
	a_bIsOnObject = isPointOnObject( a_Point, true );

	if( /*m_bConstantSizeChecker || */m_bRectangularShapeChecker ||
		m_bChangeableWidthChecker || m_bChangeableHeightChecker )
	{
		// Prepare object coordinates.
		GDT_Edit_Point startPoint;
		GDT_Edit_Point endPoint;
		getSelectedRect( startPoint, endPoint );
		GDT_Edit_Point topLeft = startPoint;
		GDT_Edit_Point topRight = GDT_Edit_Point( endPoint.x(), startPoint.y() );
		GDT_Edit_Point bottomRight = endPoint;
		GDT_Edit_Point bottomLeft = GDT_Edit_Point( startPoint.x(), endPoint.y() );

		// Check top edge.
		if( isPointOverLine( a_Point, topLeft, topRight ) &&
			(m_bRectangularShapeChecker || m_bChangeableHeightChecker) )
		{
			a_StartFoundPoint = topLeft;
			a_EndFoundPoint = topRight;
			a_EdgeType = top_edge;
			return true;
		}
		// Check bottom edge.
		else if( isPointOverLine( a_Point, bottomRight, bottomLeft ) &&
				 (m_bRectangularShapeChecker || m_bChangeableHeightChecker) )
		{
			a_StartFoundPoint = bottomRight;
			a_EndFoundPoint = bottomLeft;
			a_EdgeType = bottom_edge;
			return true;
		}
		// Check left edge.
		else if( isPointOverLine( a_Point, bottomLeft, topLeft ) &&
				 (m_bRectangularShapeChecker || m_bChangeableWidthChecker) )
		{
			a_StartFoundPoint = bottomLeft;
			a_EndFoundPoint = topLeft;
			a_EdgeType = left_edge;
			return true;
		}
		// Check right edge.
		else if( isPointOverLine( a_Point, topRight, bottomRight ) &&
				 (m_bRectangularShapeChecker || m_bChangeableWidthChecker) )
		{
			a_StartFoundPoint = topRight;
			a_EndFoundPoint = bottomRight;
			a_EdgeType = right_edge;
			return true;
		}
	}
	else if( a_bIsOnObject )
	{
		a_StartFoundPoint = m_StartCoords;
		a_EndFoundPoint = m_EndCoords;
		a_EdgeType = line_edge;
		return true;
	}

	return false;
}

// Check if given rectangle intersected with object or not.
bool
GDTEditableObjectGeometry::isObjectIntersectedWithRect( const GDT_Edit_Point &a_StartPoint,
													    const GDT_Edit_Point &a_EndPoint ) const
{
	// If object in received rect then return true.
	if( isObjectInRect( a_StartPoint, a_EndPoint ) )
	{
		return true;
	}
	else
	{
		// If object has rectangular shape check intersection with rectangle.
		if( m_bConstantSizeChecker || m_bRectangularShapeChecker )
		{
			if( isRectangleIntersectsWithRectangle( m_StartCoords, m_EndCoords, a_StartPoint, a_EndPoint ) )
				return true;
		}
		// In other case check intersection with line.
		else
		{
			if( isRectangleIntersectsWithLine( m_StartCoords, m_EndCoords, a_StartPoint, a_EndPoint ) )
				return true;
		}
	}

	return false;
}

// Check if given rectangle contains object or not.
bool
GDTEditableObjectGeometry::isObjectInRect( const GDT_Edit_Point &a_StartPoint,
										   const GDT_Edit_Point &a_EndPoint ) const
{
	return isRectangleContainsRectangle( m_StartCoords, m_EndCoords, a_StartPoint, a_EndPoint );
}

// Get shift point.
GDT_Edit_Point
GDTEditableObjectGeometry::getShiftPoint() const
{
	return m_ShiftPoint;
}

// Check if point over line.
bool
GDTEditableObjectGeometry::isPointOverLine( const GDT_Edit_Point &a_Point,
										    const GDT_Edit_Point &a_LineStartPoint,
											const GDT_Edit_Point &a_LineEndPoint,
											GDT_EDIT_DOUBLE a_Distance ) const
{
#ifndef REGION_CALCULATION
	GDT_Edit_Point parallelStart1;
	GDT_Edit_Point parallelEnd1;
	GDT_Edit_Point parallelStart2;
	GDT_Edit_Point parallelEnd2;

	// Get parallel piece.
	calculateParallelPice( a_LineStartPoint, a_LineEndPoint,
						   parallelStart1, parallelEnd1,
						   a_Distance, true );

	// Get parallel piece.
	calculateParallelPice( a_LineStartPoint, a_LineEndPoint,
						   parallelStart2, parallelEnd2,
						   a_Distance, false );

	GDT_EDIT_LONG location1;
	GDT_EDIT_LONG location2;

	// Get point position relative first group of line.
	location1 = checkPointRelativeLine( parallelStart1, parallelStart2, a_Point );
	location2 = checkPointRelativeLine( parallelEnd1, parallelEnd2, a_Point );

	// Check point location.
	if( ((location1 < 0) && (location2 < 0)) ||
		((location1 > 0) && (location2 > 0)) )
	{
		return false;
	}

	// Get point position relative first group of line.
	location1 = checkPointRelativeLine( parallelStart1, parallelEnd1, a_Point );
	location2 = checkPointRelativeLine( parallelStart2, parallelEnd2, a_Point );

	// Check point location.
	if( ((location1 < 0) && (location2 < 0)) ||
		((location1 > 0) && (location2 > 0)) )
	{
		return false;
	}

	return true;
#else
	GDT_Edit_Point parallelStart;
	GDT_Edit_Point parallelEnd;

	wxPoint polygon[5];

	// Get parallel piece.
	calculateParallelPice( a_LineStartPoint, a_LineEndPoint,
						   parallelStart, parallelEnd,
						   a_Distance, true );

	// Set parallel line coordinates in polygon.
	polygon[0] = parallelStart;
	polygon[1] = parallelEnd;

	// Get parallel piece.
	calculateParallelPice( a_LineStartPoint, a_LineEndPoint,
						   parallelStart, parallelEnd,
						   a_Distance, false );

	// Set parallel line coordinates in polygon.
	polygon[2] = parallelStart;
	polygon[3] = parallelEnd;

	// Close the polygon.
	polygon[4] = polygon[0];

	// Set region.
	wxRegion region( 5, polygon );

	// Check if point over line.
	if( region.Contains( a_Point ) )
		return true;

	return false;
#endif
}

// Get parallel piece.
void
GDTEditableObjectGeometry::calculateParallelPice( const GDT_Edit_Point &a_FirstPoint, const GDT_Edit_Point &a_SecondPoint,
												  GDT_Edit_Point &a_pFirstNewPoint, GDT_Edit_Point &a_pSecondNewPoint,
												  GDT_EDIT_DOUBLE a_Delta, bool a_bOrientation ) const
{
	GDT_EDIT_DOUBLE angle = lineAngle( a_FirstPoint, a_SecondPoint );
	angle = (a_bOrientation) ? angle - M_PI / 2: angle + M_PI / 2;

	// Calculate for first point.
	a_pFirstNewPoint.x() = floor( a_FirstPoint.x() + a_Delta * cos( angle ) );
	a_pFirstNewPoint.y() = floor( a_FirstPoint.y() + a_Delta * sin( angle ) );

	// Calculate for second point.
	a_pSecondNewPoint.x() = floor( a_SecondPoint.x() + a_Delta * cos( angle ) );
	a_pSecondNewPoint.y() = floor( a_SecondPoint.y() + a_Delta * sin( angle ) );
}

// Calculate line angle.
GDT_EDIT_DOUBLE
GDTEditableObjectGeometry::lineAngle( const GDT_Edit_Point &a_FirstPoint, const GDT_Edit_Point a_SecondPoint ) const
{
	// Calculate projections.
	GDT_EDIT_DOUBLE xProj = a_FirstPoint.x() - a_SecondPoint.x();
	GDT_EDIT_DOUBLE yProj = a_FirstPoint.y() - a_SecondPoint.y();

	// Calculate distance.
	GDT_EDIT_DOUBLE distance = sqrt( xProj * xProj + yProj * yProj );
	if( g_isDoublesEquale( distance, 0.0 ) )
	//if( distance == 0.0 )
	{
		return 0.0;
	}

	// Calculate angle.
	GDT_EDIT_DOUBLE angle = acos( (a_SecondPoint.x() - a_FirstPoint.x()) / distance );

	// Correct angle.
	angle = ((a_SecondPoint.y() - a_FirstPoint.y()) < 0) ? (2.0 * M_PI - angle) : angle;

	return angle;
}

// Check where is point relative of line.
GDT_EDIT_LONG
GDTEditableObjectGeometry::checkPointRelativeLine( const GDT_Edit_Point &a_Point1,
												   const GDT_Edit_Point &a_Point2,
												   const GDT_Edit_Point &a_PointCheck ) const
{
	return (GDT_EDIT_LONG)((a_PointCheck.x() - a_Point1.x()) * (a_PointCheck.y() - a_Point2.y()) -
						   (a_PointCheck.y() - a_Point1.y()) * (a_PointCheck.x() - a_Point2.x()));
}

// Check if rectangle contains point.
bool
GDTEditableObjectGeometry::isRectangleContainsPoint( const GDT_Edit_Point &a_CheckPoint,
													 const GDT_Edit_Point &a_StartPoint,
													 const GDT_Edit_Point &a_EndPoint ) const
{
	if( (a_StartPoint.x() <= a_CheckPoint.x()) && (a_EndPoint.x() >= a_CheckPoint.x()) &&
		(a_StartPoint.y() <= a_CheckPoint.y()) && (a_EndPoint.y() >= a_CheckPoint.y()) )
	{
		return true;
	}

	return false;
}

// Check if rectangle contains rectangle.
bool
GDTEditableObjectGeometry::isRectangleContainsRectangle( const GDT_Edit_Point &a_CheckStartPoint,
														 const GDT_Edit_Point &a_CheckEndPoint,
														 const GDT_Edit_Point &a_StartPoint,
														 const GDT_Edit_Point &a_EndPoint ) const
{
	// If both checking points in received rectangle return true.
	if( isRectangleContainsPoint( a_CheckStartPoint, a_StartPoint, a_EndPoint ) &&
		isRectangleContainsPoint( a_CheckEndPoint, a_StartPoint, a_EndPoint ) )
	{
		return true;
	}

	return false;
}

// Check if rectangle intersects with rectangle.
bool
GDTEditableObjectGeometry::isRectangleIntersectsWithRectangle( const GDT_Edit_Point &a_CheckStartPoint,
															   const GDT_Edit_Point &a_CheckEndPoint,
															   const GDT_Edit_Point &a_StartPoint,
															   const GDT_Edit_Point &a_EndPoint ) const
{
	// Prepare checking rectangle coordinates.
	GDT_Edit_Point topLeft = a_CheckStartPoint;
	GDT_Edit_Point topRight = GDT_Edit_Point( a_CheckEndPoint.x(), a_CheckStartPoint.y() );
	GDT_Edit_Point bottomRight = a_CheckEndPoint;
	GDT_Edit_Point bottomLeft = GDT_Edit_Point( a_CheckStartPoint.x(), a_CheckEndPoint.y() );

	// Check lines and received rectangle intersection state.
	if( isRectangleIntersectsWithLine( topLeft, topRight, a_StartPoint, a_EndPoint ) )
		return true;
	else if( isRectangleIntersectsWithLine( topRight, bottomRight, a_StartPoint, a_EndPoint ) )
		return true;
	else if( isRectangleIntersectsWithLine( bottomRight, bottomLeft, a_StartPoint, a_EndPoint ) )
		return true;
	else if( isRectangleIntersectsWithLine( bottomLeft, topLeft, a_StartPoint, a_EndPoint ) )
		return true;

	return false;
}

// Check if rectangle intersects with rectangle.
bool
GDTEditableObjectGeometry::isRectangleIntersectsWithLine( const GDT_Edit_Point &a_LineStartPoint,
														  const GDT_Edit_Point &a_LineEndPoint,
														  const GDT_Edit_Point &a_StartPoint,
														  const GDT_Edit_Point &a_EndPoint ) const
{
	// If some of checking points in received rectangle return true.
	if( isRectangleContainsPoint( a_LineStartPoint, a_StartPoint, a_EndPoint ) ||
		isRectangleContainsPoint( a_LineEndPoint, a_StartPoint, a_EndPoint ) )
	{
		return true;
	}

	// Prepare rectangle coordinates.
	GDT_Edit_Point pPointRect[4];
	pPointRect[0].x() = a_StartPoint.x();
	pPointRect[0].y() = a_StartPoint.y();
	pPointRect[1].x() = a_StartPoint.x();
	pPointRect[1].y() = a_EndPoint.y();
	pPointRect[2].x() = a_EndPoint.x();
	pPointRect[2].y() = a_EndPoint.y();
	pPointRect[3].x() = a_EndPoint.x();
	pPointRect[3].y() = a_StartPoint.y();

	// Check intersection.
	for( int i = 0; i < 4; i++ )
	{
		int k = ((i == 3) ? 0 : i + 1);
		if( getPiecePieceIntersectionState( a_LineStartPoint, a_LineEndPoint, pPointRect[i], pPointRect[k] ) )
			return true;
	}

	return false;
}

// Check if two pieces are intersected or not.
bool
GDTEditableObjectGeometry::getPiecePieceIntersectionState( const GDT_Edit_Point &a_StartPoint1,
														   const GDT_Edit_Point &a_EndPoint1,
														   const GDT_Edit_Point &a_StartPoint2,
														   const GDT_Edit_Point &a_EndPoint2 ) const
{
	// This indexes should sign the intersection state.
	GDT_EDIT_DOUBLE index1, index2;

	// Lines are parallel.
	if( (a_EndPoint2.y() - a_StartPoint2.y()) * (a_EndPoint1.x() - a_StartPoint1.x()) -
		(a_EndPoint2.x() - a_StartPoint2.x()) * (a_EndPoint1.y() - a_StartPoint1.y()) == 0 )
	{
		return false;
	}

	// Calculate indexes.
	index1 = ((a_EndPoint2.x() - a_StartPoint2.x()) * (a_StartPoint1.y() - a_StartPoint2.y()) -
			   (a_EndPoint2.y() - a_StartPoint2.y()) * (a_StartPoint1.x() - a_StartPoint2.x())) /
			  ((a_EndPoint2.y() - a_StartPoint2.y()) * (a_EndPoint1.x() - a_StartPoint1.x()) -
			   (a_EndPoint2.x() - a_StartPoint2.x()) * (a_EndPoint1.y() - a_StartPoint1.y()));

	index2 = ((a_EndPoint1.x() - a_StartPoint1.x()) * (a_StartPoint1.y() - a_StartPoint2.y()) -
			   (a_EndPoint1.y() - a_StartPoint1.y()) * (a_StartPoint1.x() - a_StartPoint2.x())) /
			  ((a_EndPoint2.y() - a_StartPoint2.y()) * (a_EndPoint1.x() - a_StartPoint1.x()) -
			   (a_EndPoint2.x() - a_StartPoint2.x()) * (a_EndPoint1.y() - a_StartPoint1.y()));

	// Check intersection state.
	if( (index1 < 0 || index1 > 1) || (index2 < 0 || index2 > 1) )
		return false;

	return true;
}

// Get selected rect.
void
GDTEditableObjectGeometry::getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const
{
	a_StartPoint = m_StartCoords - SELECTION_MARGIN;
	a_EndPoint = m_EndCoords + SELECTION_MARGIN;
}

} // namespace GDTEditor
