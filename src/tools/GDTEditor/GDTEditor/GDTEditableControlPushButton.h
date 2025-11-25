#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlPushButton : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlPushButton();

	// Copy constructor.
	GDTEditableControlPushButton( const GDTEditableControlPushButton &a_Obj );

	// Destructor.
	~GDTEditableControlPushButton();

	// Assignment operator.
	GDTEditableControlPushButton& operator=( const GDTEditableControlPushButton &a_Obj );

	// For name.
	virtual void setName( const std::string &a_strName );

	// Function to create object which should represent control.
	virtual wxControl* createObject();
};

} // namespace GDTEditor
