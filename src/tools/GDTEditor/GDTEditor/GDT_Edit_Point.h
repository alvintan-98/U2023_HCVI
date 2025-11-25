#pragma once

#include "GDTEditorDefinitions.h"
#include "wx/gdicmn.h"

namespace GDTEditor
{

class GDT_Edit_Point
{
public:
	// Default constructor.
	GDT_Edit_Point();

	// Object creation constructor.
	GDT_Edit_Point( GDT_EDIT_DOUBLE a_X, GDT_EDIT_DOUBLE a_Y );

	// Object creation from wxPoint object.
	GDT_Edit_Point( const wxPoint &a_Point );

	// Copy constructor.
	GDT_Edit_Point( const GDT_Edit_Point &a_Obj );

	// Destructor.
	~GDT_Edit_Point(){}

	// Assignment operator.
	GDT_Edit_Point& operator=( const GDT_Edit_Point &a_Obj );

	// Convert to wxPoint.
	operator wxPoint();
	operator const wxPoint() const;

	// Compare operators.
	bool operator==( const GDT_Edit_Point &a_Obj );
	bool operator!=( const GDT_Edit_Point &a_Obj );
	bool operator==( const GDT_Edit_Point &a_Obj ) const;
	bool operator!=( const GDT_Edit_Point &a_Obj ) const;

	// Arithmetical operators.
	GDT_Edit_Point operator+( const GDT_Edit_Point &a_Obj );
	GDT_Edit_Point operator-( const GDT_Edit_Point &a_Obj );
	GDT_Edit_Point& operator+=( const GDT_Edit_Point &a_Obj );
	GDT_Edit_Point& operator-=( const GDT_Edit_Point &a_Obj );
	GDT_Edit_Point operator+( const GDT_Edit_Point &a_Obj ) const;
	GDT_Edit_Point operator-( const GDT_Edit_Point &a_Obj ) const;

	GDT_Edit_Point operator+( GDT_EDIT_DOUBLE a_Measure );
	GDT_Edit_Point operator-( GDT_EDIT_DOUBLE a_Measure );
	GDT_Edit_Point& operator+=( GDT_EDIT_DOUBLE a_Measure );
	GDT_Edit_Point& operator-=( GDT_EDIT_DOUBLE a_Measure );
	GDT_Edit_Point operator+( GDT_EDIT_DOUBLE a_Measure ) const;
	GDT_Edit_Point operator-( GDT_EDIT_DOUBLE a_Measure ) const;

	// Get and set functions.
	GDT_EDIT_DOUBLE& x();
	GDT_EDIT_DOUBLE& y();

	// Get functions.
	const GDT_EDIT_DOUBLE& x() const;
	const GDT_EDIT_DOUBLE& y() const;

	// Data members.
	GDT_EDIT_DOUBLE m_X;
	GDT_EDIT_DOUBLE m_Y;
};

} // namespace GDTEditor
