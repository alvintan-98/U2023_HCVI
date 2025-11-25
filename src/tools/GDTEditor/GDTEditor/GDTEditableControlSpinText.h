#pragma once

#include "GDTEditableControl.h"

namespace GDTEditor
{

class GDTEditableControlSpinText : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlSpinText();

	// Copy constructor.
	GDTEditableControlSpinText( const GDTEditableControlSpinText &a_Obj );

	// Destructor.
	~GDTEditableControlSpinText();

	// Assignment operator.
	GDTEditableControlSpinText& operator=( const GDTEditableControlSpinText &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// Function to set or reset from control in control edit mode.
	virtual void setControlEditMode( bool a_bSet = true, const GDT_Edit_Point &a_Point =
									 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Based on value control should be updated.
	virtual void setSimulateEnumes( const std::string &a_strSimulateEnums );

protected:
	// Function to reset checking area coordinates.
	virtual void resetCheckingAreaCoords();

private:
	// Current simulate string.
	wxString m_strCurrentSimulate;
};

} // namespace GDTEditor
