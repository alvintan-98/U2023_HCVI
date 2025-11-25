#pragma once

#include "GDTEditableControlComboCtrl.h"

namespace GDTEditor
{

class GDTEditableControlComboBox : public GDTEditableControlComboCtrl
{
public:
	// Default constructor.
	GDTEditableControlComboBox();

	// Copy constructor.
	GDTEditableControlComboBox( const GDTEditableControlComboBox &a_Obj );

	// Destructor.
	~GDTEditableControlComboBox();

	// Assignment operator.
	GDTEditableControlComboBox& operator=( const GDTEditableControlComboBox &a_Obj );
};

} // namespace GDTEditor
