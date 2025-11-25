#pragma once

#include "GDT_Edit_Point.h"

namespace GDTEditor
{

class GridEngine
{
public:
	// Default constructor.
	GridEngine();

	// Functions to manipulate with grid size.
	void setGridSize( GDT_EDIT_DOUBLE a_GridSize );
	GDT_EDIT_DOUBLE getGridSize() const;

	// Functions to manipulate with snap to grid checker.
	void setSnapToGridChecker( bool a_bSnapToGridChecker );
	bool getSnapToGridChecker() const;

	// Snapping to grid.
	GDT_Edit_Point snapToGrid( const GDT_Edit_Point &a_Point );

private:
	// Snap coordinate to grid.
	GDT_EDIT_INT snapCoordToGrid( GDT_EDIT_INT a_Coord, GDT_EDIT_INT a_GridSize );

private:
	GDT_EDIT_DOUBLE m_GridSize;
	bool m_bSnapToGridChecker;
};

} // namespace GDTEditor
