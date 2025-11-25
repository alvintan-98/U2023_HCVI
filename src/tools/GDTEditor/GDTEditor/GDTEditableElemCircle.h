#pragma once

#include "GDTEditableDCElem.h"

namespace GDTEditor
{

class GDTEditableElemCircle : public GDTEditableDCElem
{
public:
	// Default constructor.
	GDTEditableElemCircle();

	// Copy constructor.
	GDTEditableElemCircle( const GDTEditableElemCircle &a_Obj );

	// Destructor.
	~GDTEditableElemCircle();

	// Assignment operator.
	GDTEditableElemCircle& operator=( const GDTEditableElemCircle &a_Obj );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;
};

} // namespace GDTEditor
