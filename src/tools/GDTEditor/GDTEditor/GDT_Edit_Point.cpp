#include "GDT_Edit_Point.h"

namespace GDTEditor
{

// Default constructor.
GDT_Edit_Point::GDT_Edit_Point()
: m_X( 0.0 )
, m_Y( 0.0 )
{
}

// Object creation constructor.
GDT_Edit_Point::GDT_Edit_Point( GDT_EDIT_DOUBLE a_X, GDT_EDIT_DOUBLE a_Y )
: m_X( a_X )
, m_Y( a_Y )
{
}

// Object creation from wxPoint object.
GDT_Edit_Point::GDT_Edit_Point( const wxPoint &a_Point )
: m_X( (GDT_EDIT_DOUBLE)a_Point.x )
, m_Y( (GDT_EDIT_DOUBLE)a_Point.y )
{
}

// Copy constructor.
GDT_Edit_Point::GDT_Edit_Point( const GDT_Edit_Point &a_Obj )
{
	m_X = a_Obj.m_X;
	m_Y = a_Obj.m_Y;
}

// Assignment operator.
GDT_Edit_Point&
GDT_Edit_Point::operator=( const GDT_Edit_Point &a_Obj )
{
	m_X = a_Obj.m_X;
	m_Y = a_Obj.m_Y;

	return *this;
}

// Convert to wxPoint.
GDT_Edit_Point::operator wxPoint()
{
	wxPoint retPoint;

	retPoint.x = g_roundToInt( m_X );
	retPoint.y = g_roundToInt( m_Y );

	return retPoint;
}

GDT_Edit_Point::operator const wxPoint() const
{
	const wxPoint retPoint( g_roundToInt( m_X ), g_roundToInt( m_Y ) );

	return retPoint;
}

// Compare operators.
bool
GDT_Edit_Point::operator==( const GDT_Edit_Point &a_Obj )
{
	return (g_isDoublesEquale( m_X, a_Obj.m_X ) && g_isDoublesEquale( m_Y, a_Obj.m_Y ));
}

bool
GDT_Edit_Point::operator!=( const GDT_Edit_Point &a_Obj )
{
	return !(*this == a_Obj);
}

bool
GDT_Edit_Point::operator==( const GDT_Edit_Point &a_Obj ) const
{
	return (g_isDoublesEquale( m_X, a_Obj.m_X ) && g_isDoublesEquale( m_Y, a_Obj.m_Y ));
}

bool
GDT_Edit_Point::operator!=( const GDT_Edit_Point &a_Obj ) const
{
	return !(*this == a_Obj);
}

// Arithmetical operators.
GDT_Edit_Point
GDT_Edit_Point::operator+( const GDT_Edit_Point &a_Obj )
{
	return GDT_Edit_Point( m_X + a_Obj.m_X, m_Y + a_Obj.m_Y );
}

GDT_Edit_Point
GDT_Edit_Point::operator-( const GDT_Edit_Point &a_Obj )
{
	return GDT_Edit_Point( m_X - a_Obj.m_X, m_Y - a_Obj.m_Y );
}

GDT_Edit_Point&
GDT_Edit_Point::operator+=( const GDT_Edit_Point &a_Obj )
{
	m_X += a_Obj.m_X;
	m_Y += a_Obj.m_Y;

	return *this;
}

GDT_Edit_Point&
GDT_Edit_Point::operator-=( const GDT_Edit_Point &a_Obj )
{
	m_X -= a_Obj.m_X;
	m_Y -= a_Obj.m_Y;

	return *this;
}

GDT_Edit_Point
GDT_Edit_Point::operator+( const GDT_Edit_Point &a_Obj ) const
{
	return GDT_Edit_Point( m_X + a_Obj.m_X, m_Y + a_Obj.m_Y );
}

GDT_Edit_Point
GDT_Edit_Point::operator-( const GDT_Edit_Point &a_Obj ) const
{
	return GDT_Edit_Point( m_X - a_Obj.m_X, m_Y - a_Obj.m_Y );
}

GDT_Edit_Point
GDT_Edit_Point::operator+( GDT_EDIT_DOUBLE a_Measure )
{
	return GDT_Edit_Point( m_X + a_Measure, m_Y + a_Measure );
}

GDT_Edit_Point
GDT_Edit_Point::operator-( GDT_EDIT_DOUBLE a_Measure )
{
	return GDT_Edit_Point( m_X - a_Measure, m_Y - a_Measure );
}

GDT_Edit_Point&
GDT_Edit_Point::operator+=( GDT_EDIT_DOUBLE a_Measure )
{
	m_X += a_Measure;
	m_Y += a_Measure;

	return *this;
}

GDT_Edit_Point&
GDT_Edit_Point::operator-=( GDT_EDIT_DOUBLE a_Measure )
{
	m_X -= a_Measure;
	m_Y -= a_Measure;

	return *this;
}

GDT_Edit_Point
GDT_Edit_Point::operator+( GDT_EDIT_DOUBLE a_Measure ) const
{
	return GDT_Edit_Point( m_X + a_Measure, m_Y + a_Measure );
}

GDT_Edit_Point
GDT_Edit_Point::operator-( GDT_EDIT_DOUBLE a_Measure ) const
{
	return GDT_Edit_Point( m_X - a_Measure, m_Y - a_Measure );
}

// Get and set functions.
GDT_EDIT_DOUBLE&
GDT_Edit_Point::x()
{
	return m_X;
}

GDT_EDIT_DOUBLE&
GDT_Edit_Point::y()
{
	return m_Y;
}

// Get functions.
const GDT_EDIT_DOUBLE&
GDT_Edit_Point::x() const
{
	return m_X;
}

const GDT_EDIT_DOUBLE&
GDT_Edit_Point::y() const
{
	return m_Y;
}

} // namespace GDTEditor
