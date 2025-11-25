#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlLed : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlLed();

	// Copy constructor.
	GDTEditableControlLed( const GDTEditableControlLed &a_Obj );

	// Destructor.
	~GDTEditableControlLed();

	// Assignment operator.
	GDTEditableControlLed& operator=( const GDTEditableControlLed &a_Obj );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;
};

} // namespace GDTEditor
