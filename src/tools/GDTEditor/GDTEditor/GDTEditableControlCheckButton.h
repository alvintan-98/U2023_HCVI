#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlCheckButton : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlCheckButton();

	// Copy constructor.
	GDTEditableControlCheckButton( const GDTEditableControlCheckButton &a_Obj );

	// Destructor.
	~GDTEditableControlCheckButton();

	// Assignment operator.
	GDTEditableControlCheckButton& operator=( const GDTEditableControlCheckButton &a_Obj );

	// For name.
	virtual void setName( const std::string &a_strName );

	// Function to create object which should represent control.
	virtual wxControl* createObject();
};

} // namespace GDTEditor
