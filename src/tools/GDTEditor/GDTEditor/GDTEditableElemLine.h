#pragma once

#include "GDTEditableDCElem.h"

namespace GDTEditor
{

class GDTEditableElemLine : public GDTEditableDCElem
{
public:
	// Default constructor.
	GDTEditableElemLine();

	// Copy constructor.
	GDTEditableElemLine( const GDTEditableElemLine &a_Obj );

	// Destructor.
	~GDTEditableElemLine();

	// Assignment operator.
	GDTEditableElemLine& operator=( const GDTEditableElemLine &a_Obj );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;
};

} // namespace GDTEditor
