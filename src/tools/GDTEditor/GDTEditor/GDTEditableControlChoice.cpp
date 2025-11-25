#include "GDTEditableControlChoice.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlChoice::GDTEditableControlChoice()
: GDTEditableControlComboCtrl()
{
}

// Copy constructor.
GDTEditableControlChoice::GDTEditableControlChoice( const GDTEditableControlChoice &a_Obj )
: GDTEditableControlComboCtrl( a_Obj )
{
}

// Destructor.
GDTEditableControlChoice::~GDTEditableControlChoice()
{
}

// Assignment operator.
GDTEditableControlChoice&
GDTEditableControlChoice::operator=( const GDTEditableControlChoice &a_Obj )
{
	GDTEditableControlComboCtrl::operator=( a_Obj );

	return *this;
}

} // namespace GDTEditor
