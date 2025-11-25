#pragma once

#include "EditingEngine.h"

namespace GDTEditor
{

class SelectEngine : public EditingEngine
{
public:
	// Default constructor.
	SelectEngine();

	// Copy constructor.
	SelectEngine( const SelectEngine &a_Obj );

	// Destructor.
	virtual ~SelectEngine();

	// Assignment operator.
	SelectEngine& operator=( const SelectEngine &a_Obj );

	// Start working.
	virtual void start( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Continue working.
	virtual void process( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// End working.
	virtual void end( const wxPoint &a_Point, GDT_EDIT_SHORT a_AccelData = No_Accel );

	// Draw action during process.
	virtual void draw( wxDC &a_DrawingDC ) const;

	// Set intersected selection checker.
	void setSelectIntersectedChecker( bool a_bSelectIntersected );

private:
	// Check if selection should include intersected objects or not.
	bool m_bSelectIntersected;
};

} // namespace GDTEditor
