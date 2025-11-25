#pragma once

#include "GDTEditableDCElem.h"

namespace GDTEditor
{

class GDTEditableElemText : public GDTEditableDCElem
{
public:
	// Default constructor.
	GDTEditableElemText();

	// Copy constructor.
	GDTEditableElemText( const GDTEditableElemText &a_Obj );

	// Destructor.
	~GDTEditableElemText();

	// Assignment operator.
	GDTEditableElemText& operator=( const GDTEditableElemText &a_Obj );

	// For coordinates.
	virtual void setStartCoords( const GDT_Edit_Point &a_StartCoords );
	virtual void setStartCoords( GDT_EDIT_DOUBLE a_StartCoordX, GDT_EDIT_DOUBLE a_StartCoordY );
	virtual void setX1( GDT_EDIT_DOUBLE a_X1 );
	virtual void setY1( GDT_EDIT_DOUBLE a_Y1 );

	// Virtual function to sets text string.
	virtual void setTextString( const std::string &a_strTextString );

	// Virtual function to sets font family.
	virtual void setTextFontFamily( Font_Family a_TextFontFam );

	// Virtual function to set font points.
	virtual void setTextFontPoints( unsigned int a_uiTextFontPoints );

	// Draw GDT control.
	virtual void draw( wxDC &a_DrawingDC, bool a_bSelected = false, const GDT_Edit_Point &a_ShiftPoint = GDT_Edit_Point( 0.0, 0.0 ) ) const;

	// Update view after initializing.
	virtual void updateWorkingArea();

	// Check if given point over object area.
	virtual bool isPointOnObject( const GDT_Edit_Point &a_Point,
								  bool a_bCalculateMargins = false,
								  bool a_bForSelection = false ) const;

protected:
	// Get selected rect.
	virtual void getSelectedRect( GDT_Edit_Point &a_StartPoint, GDT_Edit_Point &a_EndPoint ) const;

	// Calculate text size.
	void calculateTextSize();

private:
	// Current font family.
	wxFontFamily m_CurFontFamily;

	// Current font face name.
	wxString m_strFontFaceName;
};

} // namespace GDTEditor
