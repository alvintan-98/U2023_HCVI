#pragma once

#include "GDTEditableControl.h"

class CustomComboCtrl;

namespace GDTEditor
{

class GDTEditableControlComboCtrl : public GDTEditableControl
{
public:
	// Default constructor.
	GDTEditableControlComboCtrl();

	// Copy constructor.
	GDTEditableControlComboCtrl( const GDTEditableControlComboCtrl &a_Obj );

	// Destructor.
	~GDTEditableControlComboCtrl();

	// Assignment operator.
	GDTEditableControlComboCtrl& operator=( const GDTEditableControlComboCtrl &a_Obj );

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// Function to set or reset from control in control edit mode.
	virtual void setControlEditMode( bool a_bSet = true, const GDT_Edit_Point &a_Point =
									 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Based on value controls should change width.
	virtual void setCharsCount( GDT_EDIT_INT a_CharsCount );

	// Based on value control should change width and updated.
	virtual void setSimulateEnumes( const std::string &a_strSimulateEnums );

protected:
	// Function to reset checking area coordinates.
	virtual void resetCheckingAreaCoords();

	// Function to calculate and update control.
	void calculateMaximumOfCharsCountAndSimulateEnumsAndUpdate();

private:
	// Editable combo control.
	CustomComboCtrl *m_pEditableComboCtrl;

	// Current simulate string.
	wxString m_strCurrentSimulate;
};

} // namespace GDTEditor
