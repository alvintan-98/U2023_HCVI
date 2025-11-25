#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlLabel : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlLabel();

	// Copy constructor.
	GDTEditableControlLabel( const GDTEditableControlLabel &a_Obj );

	// Destructor.
	~GDTEditableControlLabel();

	// Assignment operator.
	GDTEditableControlLabel& operator=( const GDTEditableControlLabel &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();
};

} // namespace GDTEditor
