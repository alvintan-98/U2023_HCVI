#include "GDTEditableControlComboBox.h"

namespace GDTEditor
{

// Default constructor.
GDTEditableControlComboBox::GDTEditableControlComboBox()
: GDTEditableControlComboCtrl()
{
}

// Copy constructor.
GDTEditableControlComboBox::GDTEditableControlComboBox( const GDTEditableControlComboBox &a_Obj )
: GDTEditableControlComboCtrl( a_Obj )
{
}

// Destructor.
GDTEditableControlComboBox::~GDTEditableControlComboBox()
{
}

// Assignment operator.
GDTEditableControlComboBox&
GDTEditableControlComboBox::operator=( const GDTEditableControlComboBox &a_Obj )
{
	GDTEditableControlComboCtrl::operator=( a_Obj );

	return *this;
}

} // namespace GDTEditor
