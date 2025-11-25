#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlText : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlText();

	// Copy constructor.
	GDTEditableControlText( const GDTEditableControlText &a_Obj );

	// Destructor.
	~GDTEditableControlText();

	// Assignment operator.
	GDTEditableControlText& operator=( const GDTEditableControlText &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();
};

} // namespace GDTEditor
