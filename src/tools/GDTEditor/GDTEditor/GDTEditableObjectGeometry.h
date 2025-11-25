#pragma once

#include "GDT_Edit_Point.h"

namespace GDTEditor
{

class GDTEditableObject;

class GDTEditableObjectGeometry
{
public:
	// Default constructor.
	GDTEditableObjectGeometry();

	// Copy constructor.
	GDTEditableObjectGeometry( const GDTEditableObjectGeometry &a_Obj );

	// Destructor.
	virtual ~GDTEditableObjectGeometry();

	// Assignment operator.
	GDTEditableObjectGeometry& operator=( const GDTEditableObjectGeometry &a_Obj );

	// For coordinates.
	virtual void setStartCoords( const GDT_Edit_Point &a_StartCoords );
	virtual void setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY );
	virtual GDT_Edit_Point getStartCoords() const;
	virtual void setX1( GDT_EDIT_DOUBLE a_X1 );
	virtual GDT_EDIT_DOUBLE getX1() const;
	virtual void setY1( GDT_EDIT_DOUBLE a_Y1 );
	virtual GDT_EDIT_DOUBLE getY1() const;

	virtual void setEndCoords( const GDT_Edit_Point &a_EndCoords );
	virtual void setEndCoords( GDT_EDIT_DOUBLE a_EndCoordX, GDT_EDIT_DOUBLE a_EndCoordY );
	virtual GDT_Edit_Point getEndCoords() const;
	virtual void setX2( GDT_EDIT_DOUBLE a_X2 );
	virtual GDT_EDIT_DOUBLE getX2() const;
	virtual void setY2( GDT_EDIT_DOUBLE a_Y2 );
	virtual GDT_EDIT_DOUBLE getY2() const;

	// For size.
	virtual void setWidth( GDT_EDIT_DOUBLE a_Width );
	virtual GDT_EDIT_DOUBLE getWidth() const;
	virtual void setHeight( GDT_EDIT_DOUBLE a_Height );
	virtual GDT_EDIT_DOUBLE getHeight() const;

	// Change coordinates.
	virtual void increaseCoords( const GDT_Edit_Point &a_StepSize );
	virtual void increaseCoords( GDT_EDIT_DOUBLE a_StepSize );

	// For object existing checker.
	bool getObjectChecker() const;

	// For binding point checker.
	bool getConstantSizeChecker() const;

	// For rectangular shape checker.
	bool getRectangularShapeChecker() const;

	// For circular shape checker.
	bool getCircularShapeChecker() const;

	// For changeable height checker.
	bool getChangeableHeightChecker() const;

	// For changeable width checker.
	bool getChangeableWidthChecker() const;

	// For centered shape checker.
	bool getCenteredShapeChecker() const;

	// Check if given point over object area.
	virtual bool isPointOnObject( const GDT_Edit_Point &a_Point,
								  bool a_bCalculateMargins = false,
								  bool a_bForSelection = false ) const;

	// Check if given point over some vertex.
	/*
		Function returns the type of found vertex and additional information
		about position of point relative object.
	*/
	virtual bool isPointOnVertex( const GDT_Edit_Point &a_Point,
								  GDT_Edit_Point &a_FoundPoint,
								  VertexType &a_VertexType,
								  bool &a_bIsOnObject ) const;

	// Check if given point over some edge.
	/*
		Function returns the type of found edge and additional information
		about position of point relative object.
	*/
	virtual bool isPointOnEdge( const GDT_Edit_Point &a_Point,
								GDT_Edit_Point &a_StartFoundPoint,
								GDT_Edit_Point &a_EndFoundPoint,
								EdgeType &a_EdgeType,
								bool &a_bIsOnObject ) const;

	// Check if given rectangle intersected with object or not.
	virtual bool isObjectIntersectedWithRect( const GDT_Edit_Point &a_StartPoint,
											  const GDT_Edit_Point &a_EndPoint ) const;

	// Check if given rectangle contains object or not.
	virtual bool isObjectInRect( const GDT_Edit_Point &a_StartPoint,
								 const GDT_Edit_Point &a_EndPoint ) const;

	// Get shift point.
	GDT_Edit_Point getShiftPoint() const;

protected:
	// Check if point over line.
	bool isPointOverLine( const GDT_Edit_Point &a_Point,
						  const GDT_Edit_Point &a_LineStartPoint,
						  const GDT_Edit_Point &a_LineEndPoint,
						  GDT_EDIT_DOUBLE a_Distance = EDGE_SEARCHING_REGION ) const;

	// Get parallel piece.
	void calculateParallelPice( const GDT_Edit_Point &a_FirstPoint, const GDT_Edit_Point &a_SecondPoint,
								GDT_Edit_Point &a_pFirstNewPoint, GDT_Edit_Point &a_pSecondNewPoint,
								GDT_EDIT_DOUBLE a_Delta, bool a_bOrientation ) const;

	// Calculate line angle.
	GDT_EDIT_DOUBLE lineAngle( const GDT_Edit_Point &a_FirstPoint, const GDT_Edit_Point a_SecondPoint ) const;

	// Check where is point relative of line.
	GDT_EDIT_LONG checkPointRelativeLine( const GDT_Edit_Point &a_Point1,
										  const GDT_Edit_Point &a_Point2,
										  const GDT_Edit_Point &a_PointCheck ) const;

	// Check if rectangle contains point.
	bool isRectangleContainsPoint( const GDT_Edit_Point &a_CheckPoint,
								   const GDT_Edit_Point &a_StartPoint,
								   const GDT_Edit_Point &a_EndPoint ) const;

	// Check if rectangle contains rectangle.
	bool isRectangleContainsRectangle( const GDT_Edit_Point &a_CheckStartPoint,
									   const GDT_Edit_Point &a_CheckEndPoint,
									   const GDT_Edit_Point &a_StartPoint,
									   const GDT_Edit_Point &a_EndPoint ) const;

	// Check if rectangle intersects with rectangle.
	bool isRectangleIntersectsWithRectangle( const GDT_Edit_Point &a_CheckStartPoint,
											 const GDT_Edit_Point &a_CheckEndPoint,
											 const GDT_Edit_Point &a_StartPoint,
											 const GDT_Edit_Point &a_EndPoint ) const;

	// Check if rectangle intersects with rectangle.
	bool isRectangleIntersectsWithLine( const GDT_Edit_Point &a_LineStartPoint,
										const GDT_Edit_Point &a_LineEndPoint,
										const GDT_Edit_Point &a_StartPoint,
										const GDT_Edit_Point &a_EndPoint ) const;

	// Check if two pieces are intersected or not.
	bool getPiecePieceIntersectionState( const GDT_Edit_Point &a_StartPoint1,
										 const GDT_Edit_Point &a_EndPoint1,
										 const GDT_Edit_Point &a_StartPoint2,
										 const GDT_Edit_Point &a_EndPoint2 ) const;

	// Get selected rect.
	virtual void getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const;

protected:
	// Coordinates.
	GDT_Edit_Point m_StartCoords;
	GDT_Edit_Point m_EndCoords;

	// Has object checker.
	bool m_bHasObject;

	// Has sub controls checker.
	bool m_bHasSubContols;

	// Constant size checker.
	bool m_bConstantSizeChecker;

	// Rectangular shape checker.
	bool m_bRectangularShapeChecker;

	// Circular shape checker.
	bool m_bCircularShapeChecker;

	// Dot shape checker.
	bool m_bDotShapeChecker;

	// Height changing checker.
	bool m_bChangeableHeightChecker;

	// Width changing checker.
	bool m_bChangeableWidthChecker;

	// Centered shape checker (like element dot).
	bool m_bCenteredShapeChecker;

	// Shift point for correct snapping.
	GDT_Edit_Point m_ShiftPoint;

	// Control size.
	GDT_EDIT_DOUBLE m_Width;
	GDT_EDIT_DOUBLE m_Height;
};

} // namespace GDTEditor
