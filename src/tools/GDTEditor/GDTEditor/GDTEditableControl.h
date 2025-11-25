#pragma once

#include "GDTEditableObject.h"

#include "wx/event.h"

namespace GDTEditor
{

class GDTEditableControl : public GDTEditableObject, public wxEvtHandler
{
public:
	// Default constructor.
	GDTEditableControl();

	// Copy constructor.
	GDTEditableControl( const GDTEditableControl &a_Obj );

	// Virtual destructor (the base implementation should be in the child class).
	virtual ~GDTEditableControl();

	// Assignment operator.
	GDTEditableControl& operator=( const GDTEditableControl &a_Obj );

	// Manipulate with resizing mode.
	virtual void setResizingMode( bool a_bResizingMode );

	// For coordinates.
	virtual void setStartCoords( const GDT_Edit_Point &a_StartCoords );
	virtual void setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY );
	virtual void setX1( GDT_EDIT_DOUBLE a_X1 );
	virtual void setY1( GDT_EDIT_DOUBLE a_Y1 );

	virtual void setEndCoords( const GDT_Edit_Point &a_EndCoords );
	virtual void setEndCoords( GDT_EDIT_DOUBLE a_EndCoordX, GDT_EDIT_DOUBLE a_EndCoordY );
	virtual void setX2( GDT_EDIT_DOUBLE a_X2 );
	virtual void setY2( GDT_EDIT_DOUBLE a_Y2 );

	// For size.
	virtual void setWidth( GDT_EDIT_DOUBLE a_Width );
	virtual void setHeight( GDT_EDIT_DOUBLE a_Height );

	// Set data from string.
	// In error case should throw IncorrectDataStringExpt exception.
	virtual void setDataFromString( const std::string &a_strDataString,
									const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) );

	// Set data to string.
	virtual std::string setDataInString( const std::string &a_strSpacing = "",
										 bool a_bFromCopyCut = false,
										 const GDT_Edit_Point &a_ShiftPoint =
										 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;

	// Function to return object.
	virtual const wxControl* getObject() const;

	// Function to create object which should represent control.
	virtual wxControl* createObject();

	// Prepare object to work.
	virtual void prepareObject();
	// Restore object before destroying.
	virtual void restoreObject();

	// Functions to work with editing object existing state.
	virtual void createEditingObject();
	virtual void destroyEditingObject();

	// Function to manipulate with selection checker.
	virtual void select( bool a_bIsSelected );

	// Function to set cursor on control.
	virtual void setCursor( const wxCursor &a_Cursor );

	// Update object parameters after loading.
	virtual void updateObject();

	// Function to set or reset from control in control edit mode.
	virtual void setControlEditMode( bool a_bSet = true, const GDT_Edit_Point &a_Point =
									 GDT_Edit_Point( INCORRECT_POINT_COORD, INCORRECT_POINT_COORD ) );

	// Returns true if control in edit mode.
	bool isControlInEditMode() const;

	// Check if given coordinates over control checking area.
	bool isPointOverCeckingArea( const GDT_Edit_Point &a_Point ) const;

protected:
	// Function to reset checking area coordinates.
	virtual void resetCheckingAreaCoords();

protected:
	// Object which should represent the control.
	wxControl *m_pObject;

	// Default cursor of control.
	wxCursor m_DefaultCursor;

	// This member value should be set in true when control in edit mode.
	bool m_bControlInEditMode;

	// Member to allow check point position over control check area or not.
	bool m_bCheckPointOverControl;

	// Coordinates of check area.
	GDT_Edit_Point m_CheckAreaStartCoords;
	GDT_Edit_Point m_CheckAreaEndCoords;
};

} // namespace GDTEditor
