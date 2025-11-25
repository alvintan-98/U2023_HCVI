#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlTable : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlTable();

	// Copy constructor.
	GDTEditableControlTable( const GDTEditableControlTable &a_Obj );

	// Destructor.
	~GDTEditableControlTable();

	// Assignment operator.
	GDTEditableControlTable& operator=( const GDTEditableControlTable &a_Obj );

	// For name.
	virtual void setName( const std::string &a_strName );

	// Function to create object which should represent control.
	virtual wxControl* createObject();
};

} // namespace GDTEditor
