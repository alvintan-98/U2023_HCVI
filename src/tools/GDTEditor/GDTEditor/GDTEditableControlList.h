#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlList : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlList();

	// Copy constructor.
	GDTEditableControlList( const GDTEditableControlList &a_Obj );

	// Destructor.
	~GDTEditableControlList();

	// Assignment operator.
	GDTEditableControlList& operator=( const GDTEditableControlList &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// Based on value control should change width and updated.
	virtual void setSimulateEnumes( const std::string &a_strSimulateEnums );
};

} // namespace GDTEditor
