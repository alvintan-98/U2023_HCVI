#pragma once

#include "GDTEditableControlComboCtrl.h"

namespace GDTEditor
{

class GDTEditableControlChoice : public GDTEditableControlComboCtrl
{
public:
	// Default constructor.
	GDTEditableControlChoice();

	// Copy constructor.
	GDTEditableControlChoice( const GDTEditableControlChoice &a_Obj );

	// Destructor.
	~GDTEditableControlChoice();

	// Assignment operator.
	GDTEditableControlChoice& operator=( const GDTEditableControlChoice &a_Obj );
};

} // namespace GDTEditor
